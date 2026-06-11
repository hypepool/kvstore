#define _WIN32_WINNT 0x0600
#include <winsock2.h>
#include <windows.h>
#include <iostream>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main(int argc, char *argv[])
{
    const char *host = "127.0.0.1";
    int port = 6379;
    if (argc >= 2)
        host = argv[1];
    if (argc >= 3)
        port = stoi(argv[2]);

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cerr << "WSAStartup failed\n";
        return 1;
    }

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET)
    {
        cerr << "socket() failed\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(host);
    if (addr.sin_addr.s_addr == INADDR_NONE)
    {
        cerr << "Invalid address: " << host << "\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    if (connect(sock, (sockaddr *)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        cerr << "Could not connect to " << host << ":" << port << "\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Connected to kvstore at " << host << ":" << port << "\n";
    cout << "Commands: SET key value [EX seconds] | GET key | DEL key | EXISTS key | KEYS | PING | QUIT\n\n";

    char buf[4096];
    string line;

    while (true)
    {
        cout << "> " << flush;
        if (!getline(cin, line))
            break;
        if (line.empty())
            continue;

        line += "\n";
        send(sock, line.c_str(), (int)line.size(), 0);

        int bytes = recv(sock, buf, sizeof(buf) - 1, 0);
        if (bytes <= 0)
            break;
        buf[bytes] = '\0';
        cout << buf;

        if (line == "QUIT\n" || line == "quit\n")
            break;
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
