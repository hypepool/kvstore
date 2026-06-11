#pragma once
#include <winsock2.h>
#include <windows.h>
#include <string>
#include <unordered_map>
#include <ctime>

class Store {
public:
    Store();
    ~Store();
    bool set(const std::string& key, const std::string& value);
    bool set(const std::string& key, const std::string& value, int ttl_seconds);
    std::string get(const std::string& key);
    bool del(const std::string& key);
    bool exists(const std::string& key);
    std::string keys();

private:
    struct Entry {
        std::string value;
        bool has_expiry;
        time_t expires_at;
        Entry() : has_expiry(false), expires_at(0) {}
    };

    std::unordered_map<std::string, Entry> data_;
    CRITICAL_SECTION cs_;

    bool is_expired(const Entry& e);
};
