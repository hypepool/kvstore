#include "store.h"
#include <sstream>
using namespace std;

Store::Store() { InitializeCriticalSection(&cs_); }
Store::~Store() { DeleteCriticalSection(&cs_); }

bool Store::is_expired(const Entry &e)
{
    if (!e.has_expiry)
        return false;
    return time(nullptr) > e.expires_at;
}

bool Store::set(const string &key, const string &value)
{
    EnterCriticalSection(&cs_);
    Entry e;
    e.value = value;
    data_[key] = e;
    LeaveCriticalSection(&cs_);
    return true;
}

bool Store::set(const string &key, const string &value, int ttl_seconds)
{
    EnterCriticalSection(&cs_);
    Entry e;
    e.value = value;
    e.has_expiry = true;
    e.expires_at = time(nullptr) + ttl_seconds;
    data_[key] = e;
    LeaveCriticalSection(&cs_);
    return true;
}

string Store::get(const string &key)
{
    EnterCriticalSection(&cs_);
    auto it = data_.find(key);
    if (it == data_.end())
    {
        LeaveCriticalSection(&cs_);
        return "-ERR key not found\n";
    }
    if (is_expired(it->second))
    {
        data_.erase(it);
        LeaveCriticalSection(&cs_);
        return "-ERR key not found\n";
    }
    string result = "+" + it->second.value + "\n";
    LeaveCriticalSection(&cs_);
    return result;
}

bool Store::del(const string &key)
{
    EnterCriticalSection(&cs_);
    auto it = data_.find(key);
    bool deleted = false;
    if (it != data_.end() && !is_expired(it->second))
    {
        data_.erase(it);
        deleted = true;
    }
    else if (it != data_.end())
    {
        data_.erase(it);
    }
    LeaveCriticalSection(&cs_);
    return deleted;
}

bool Store::exists(const string &key)
{
    EnterCriticalSection(&cs_);
    auto it = data_.find(key);
    bool found = false;
    if (it != data_.end() && !is_expired(it->second))
    {
        found = true;
    }
    else if (it != data_.end())
    {
        data_.erase(it);
    }
    LeaveCriticalSection(&cs_);
    return found;
}

string Store::keys()
{
    EnterCriticalSection(&cs_);
    ostringstream oss;
    int count = 0;
    auto it = data_.begin();
    while (it != data_.end())
    {
        if (is_expired(it->second))
        {
            it = data_.erase(it);
        }
        else
        {
            oss << it->first << "\n";
            count++;
            ++it;
        }
    }
    LeaveCriticalSection(&cs_);
    return count == 0 ? "(empty)\n" : oss.str();
}
