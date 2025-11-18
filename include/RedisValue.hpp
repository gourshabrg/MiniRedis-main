
#pragma once
#include <string>
#include<list>
#include<unordered_map>

enum class ValueType{
    STRING,
    LIST,
    HASH,
    NONE
};

struct RedisValue{
    ValueType type = ValueType::NONE;

    std::string strVal;
    std::list<std::string> listVal;
    std::unordered_map<std::string, std::string> hashVal;

    RedisValue() = default;

    RedisValue(const std::string &val): type(ValueType::STRING), strVal(val) {}
    RedisValue(const std::list<std::string> &val): type(ValueType::LIST), listVal(val) {}
    RedisValue(const std::unordered_map<std::string, std::string> &val): type(ValueType::HASH), hashVal(val) {}
};