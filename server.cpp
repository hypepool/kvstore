#define _WIN32_WINNT 0x0600
#include <winsock2.h>
#include <windows.h>
#include <iostream>
#include <string>
using namespace std;
#include "store.h"
#include "handler.h"

struct ClientArgs
{
    SOCKET sock;
    Store *store;
};

static DWORD WINAPI client_thread(LPVOID arg)
{
    ClientArgs *args = (ClientArgs *)arg;
    SOCKET client_sock = args->sock;
    Store *store = args->store;
    delete args;

    cout << "[+] Client connected" << endl;

    Handler handler(*store);
    char buf[4096];
    string leftover;

    while (true)
    {
        int bytes = recv(client_sock, buf, sizeof(buf) - 1, 0);
        if (bytes <= 0)
            break;

        buf[bytes] = '\0';
        leftover += buf;

        size_t pos;
        while ((pos = leftover.find('\n')) != string::npos)
        {
            string command = leftover.substr(0, pos);
            leftover.erase(0, pos + 1);
            while (!command.empty() && command.back() == '\r')
                command.pop_back();

            cout << "[>] " << command << endl;

            if (command == "QUIT" || command == "quit")
            {
                send(client_sock, "+BYE\n", 5, 0);
                cout << "[-] Client disconnected" << endl;
                closesocket(client_sock);
                return 0;
            }

            string response = handler.handle(command);
            cout << "[<] " << response;
            send(client_sock, response.c_str(), (int)response.size(), 0);
        }
    }

    cout << "[-] Client disconnected" << endl;
    closesocket(client_sock);
    return 0;
}

int main(int argc, char *argv[])
{
    int port = 6379;
    if (argc == 2)
        port = stoi(argv[1]);

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cerr << "WSAStartup failed\n";
        return 1;
    }

    SOCKET server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == INVALID_SOCKET)
    {
        cerr << "socket() failed\n";
        WSACleanup();
        return 1;
    }

    int opt = 1;
    setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(server_sock, (sockaddr *)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        cerr << "bind() failed on port " << port << "\n";
        closesocket(server_sock);
        WSACleanup();
        return 1;
    }

    listen(server_sock, SOMAXCONN);
    cout << "kvstore listening on port " << port << "\n";

    Store store;

    while (true)
    {
        SOCKET client_sock = accept(server_sock, nullptr, nullptr);
        if (client_sock == INVALID_SOCKET)
            continue;

        ClientArgs *args = new ClientArgs{client_sock, &store};
        HANDLE thread = CreateThread(nullptr, 0, client_thread, args, 0, nullptr);
        if (thread)
        {
            CloseHandle(thread);
        }
        else
        {
            delete args;
            closesocket(client_sock);
        }
    }
}
