#include "handler.h"
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>
using namespace std;

static vector<string> split(const string &s)
{
    istringstream iss(s);
    vector<string> tokens;
    string token;
    while (iss >> token)
        tokens.push_back(token);
    return tokens;
}

static string to_upper(string s)
{
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c)
              { return toupper(c); });
    return s;
}

string Handler::handle(const string &command)
{
    auto tokens = split(command);
    if (tokens.empty())
        return "-ERR empty command\n";

    string cmd = to_upper(tokens[0]);

    if (cmd == "SET")
    {
        if (tokens.size() == 3)
        {
            store_.set(tokens[1], tokens[2]);
            return "+OK\n";
        }
        if (tokens.size() == 5 && to_upper(tokens[3]) == "EX")
        {
            try
            {
                int ttl = stoi(tokens[4]);
                store_.set(tokens[1], tokens[2], ttl);
                return "+OK\n";
            }
            catch (...)
            {
                return "-ERR invalid TTL\n";
            }
        }
        return "-ERR usage: SET key value [EX seconds]\n";
    }

    if (cmd == "GET")
    {
        if (tokens.size() != 2)
            return "-ERR usage: GET key\n";
        return store_.get(tokens[1]);
    }

    if (cmd == "DEL")
    {
        if (tokens.size() != 2)
            return "-ERR usage: DEL key\n";
        return store_.del(tokens[1]) ? ":1\n" : ":0\n";
    }

    if (cmd == "EXISTS")
    {
        if (tokens.size() != 2)
            return "-ERR usage: EXISTS key\n";
        return store_.exists(tokens[1]) ? ":1\n" : ":0\n";
    }

    if (cmd == "KEYS")
        return store_.keys();

    if (cmd == "PING")
        return "+PONG\n";

    return "-ERR unknown command '" + tokens[0] + "'\n";
}
