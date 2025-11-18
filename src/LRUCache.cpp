

#include"./LRUCache.hpp"

#include<iostream>
#include<string>
#include<list>

void LRUCache::removeNode(Node *node){
     node -> prev -> next = node -> next;
     node -> next -> prev = node -> prev;
}

void LRUCache::addToFront(Node *node){
    node -> next = head -> next;
    node -> next -> prev = node;
    head -> next = node;
    node -> prev = head; 
}

LRUCache::LRUCache(int capacity){
    this -> capacity = capacity;
    this -> size = 0;
    RedisValue dummy("dummy");
    head = new Node("dummy", dummy);
    tail = new Node("dummy", dummy);
    head -> next = tail;
    tail -> prev = head;
}

LRUCache::~LRUCache(){
    Node *current = head;
    while(current){
        Node *temp = current -> next;
        delete current;
        current = temp;
    }
}

RedisValue LRUCache::get(const std::string &key){
    
    if(cache.count(key) == 0){
        return RedisValue{};
    }

    Node* node = cache[key];

    removeNode(node);
    addToFront(node);

    return node -> value;
}

void LRUCache::set(const std::string &key, const RedisValue &value){
   if(cache.count(key)){
      Node* node = cache[key];
      node -> value = value;
      removeNode(node);
      addToFront(node);
    
   }else{
     if(size >= capacity){
        Node *lru = tail -> prev;
        removeNode(lru);
        cache.erase(lru -> key);
        delete lru;
        size--;
     }
     Node *newNode = new Node(key, value);
     addToFront(newNode);
     cache[key] = newNode;
     size++;
   }
}


bool LRUCache::remove(const std::string &key){

    if(cache.count(key) == 0)
    return false;

    Node* node = cache[key];
    removeNode(node);
    cache.erase(key);
    delete node;
    size--;
    return true;
}

std::vector<std::tuple<std::string,ValueType, std::string>> LRUCache::serialize() const{

 
   std::vector<std::tuple<std::string,ValueType, std::string>> result;

   for(auto &[key, node] : cache){
    if(node->value.type == ValueType::STRING){
        result.push_back({key, ValueType::STRING, node -> value.strVal});
    }
    else if(node->value.type == ValueType::LIST){
        std::string curr = "";
        for(auto &listElement : node->value.listVal){
            curr += listElement + ",";
        }
        if(!curr.empty()){
             curr.pop_back();
        }
        result.push_back({key, ValueType::LIST, curr});
    }else if(node->value.type == ValueType::HASH){
        std::string curr = "";
        for(auto &[field, val] : node->value.hashVal){
            curr += field + "_" + val + ",";
        }
        if(!curr.empty()){
             curr.pop_back();
        }
        result.push_back({key, ValueType::HASH, curr});
    }
   }

   return result;
}

void LRUCache::clear(){
    Node* current = head -> next;
    while(current != tail){
        Node* temp = current -> next;
        delete current;
        current = temp;
    }

    head -> next = tail;
    tail -> prev = head;

    cache.clear();
    size = 0;
}


bool LRUCache::append(const std::string &key,const RedisValue &value){
    if(cache.find(key) == cache.end()){
        return false;
    }

    Node* node = cache[key];

    if(node->value.type != ValueType::STRING || value.type != ValueType::STRING)
    return false;

    node -> value.strVal += value.strVal;

    removeNode(node);
    addToFront(node);

    return true;
}

bool LRUCache::exists(const std::string &key){
    return cache.count(key) > 0;
}

bool LRUCache::incr(const std::string &key,  std::string &newValue, int incrementValue){
    
    if(cache.count(key)){

        Node* node = cache[key];

        if(node->value.type != ValueType::STRING)
        return false;
        
        try{
            int num = std::stoi(node -> value.strVal);
            num += incrementValue;
            node -> value.strVal = std::to_string(num);
            newValue = node -> value.strVal;
        }catch(...){
            return false;
        }
        
        removeNode(node);
        addToFront(node);
    }else{
        RedisValue curr(std::to_string(incrementValue));
        set(key, curr);
        newValue = std::to_string(incrementValue);
    }

    return true;
}

bool LRUCache::decr(const std::string &key,std::string &newValue, int decrementValue){
    
    if(cache.count(key)){

        Node* node = cache[key];

        if(node->value.type != ValueType::STRING)
        return false;
      
        try{
            int num = std::stoi(node -> value.strVal);
            num -= decrementValue;
            node -> value.strVal = std::to_string(num);
            newValue = node -> value.strVal;
        }catch(...){
            return false;
        }
        
        removeNode(node);
        addToFront(node);
    }else{
        RedisValue curr(std::to_string(-decrementValue));
        set(key, curr);
        newValue = std::to_string(-decrementValue);
    }

    return true;
}

bool LRUCache::rename(const std::string &oldkey, const std::string &newkey){
    if(cache.count(oldkey)){

        if(cache.count(newkey)){
            removeNode(cache[newkey]);
            cache.erase(newkey);
        }
        
        Node* node = cache[oldkey];
        cache.erase(oldkey);
        node -> key = newkey;
        cache[newkey] = node;

        removeNode(node);
        addToFront(node);

        return true;
    }else{
        return false;
    }
}

