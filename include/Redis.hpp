
#pragma once  //This tells the compiler: Include this header file only once per translation unit
              //It prevents duplicate definitions caused by multiple inclusions of the same header file
#include"./LRUCache.hpp"
#include<string>
#include<chrono>
#include<mutex>
#include<unordered_map>
#include<atomic>

class Redis{

    private:
    LRUCache store;
    std::unordered_map<std::string, std::chrono::steady_clock::time_point> expiry;  //stores expiration time for eacfch key.
    std::mutex mtx;

    public:

    Redis(int capacity = 100);

    std::atomic<bool> stopFlag = false;  //Use std::atomic<bool> whenever a flag is shared between threads.

    void startTTLThread();

    void set(const std::string &key,const RedisValue &value);
    RedisValue get(const std::string &key);
    bool del(const std::string &key);
    bool expire(const std::string &key, int seconds);
    int ttl (const std:: string &key);  //time to live
    void cleanExpiredKeys();

    void saveToFile(const std::string &filename);
    void loadFromFile(const std::string &filename);


    int append(const std::string &key, const RedisValue &val);
    bool exists(const std::string &key);

    bool incr(const std::string &key, int incrementValue, std::string &newValue);
    bool decr(const std::string &key, int decrementValue, std::string &newValue);

    bool rename(const std::string &oldkey, const std::string &newkey);

    int lpush(const std::string &key, const std::string &val);
    int rpush(const std::string &key, const std::string &val);
    bool rpop(const std::string &key);
    bool lpop(const std::string &key);
    std::vector<std::string> lrange(const std::string &key, int start, int end);

    int hset(const std::string &key, const std::string &field, const std::string &val);
    std::string hget(const std::string &key, const std::string &field);
    int hdel(const std::string &key, const std::string &field);
    bool hexists(const std::string &key, const std::string &field);
    std::unordered_map<std::string, std::string> hgetall(const std::string &key);
    std::vector<std::string> hkeys(const std::string &key);
    std::vector<std::string> hvals(const std::string &key);
    int hlen(const std::string &key);

};