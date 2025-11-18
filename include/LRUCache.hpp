
#pragma once
#include<string>
#include<unordered_map>
#include<vector>
#include"./RedisValue.hpp"


class LRUCache{
    private:
    class Node{
        public:
          std::string key;
          RedisValue value;
          Node *next, *prev;
        Node(const std::string &key, const RedisValue &val):
        key(key), value(val), prev(nullptr), next(nullptr)
        {}  
    };

    Node *head, *tail;
    std::unordered_map<std::string, Node*> cache; 
    int capacity, size;

    void removeNode(Node *node);
    void addToFront(Node *node);

    public:
    LRUCache(int capacity);
    ~LRUCache();

    RedisValue get(const std::string &key);
    void set(const std::string &key, const RedisValue &value);

    bool remove(const std::string &key);
    std::vector<std::tuple<std::string,ValueType, std::string>> serialize() const;
    void clear();

    bool append(const std::string &key, const RedisValue &value);
    bool exists(const std::string &key);
    bool incr(const std::string &key, std::string &newValue, int incrementValue = 1);
    bool decr(const std::string &key, std::string &newValue, int decrementValue = 1);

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