
#include"./LRUCache.hpp"

#include<iostream>
#include<string>
#include<unordered_map>


int LRUCache::hset(const std::string &key, const std::string &field, const std::string &val){

     if(cache.count(key)){
      Node* node = cache[key];

      if(node->value.type != ValueType::HASH){
        std::cout<<"for this key type is not hash. \n";
        return 0;
      }
      
      bool isNewField = (node->value.hashVal.count(field) == 0);
      node -> value.hashVal[field] = val;

      removeNode(node);
      addToFront(node);

      return isNewField ? 1 : 0;
    
   }else{

      if(size >= capacity){
        Node *lru = tail -> prev;
        removeNode(lru);
        cache.erase(lru -> key);
        delete lru;
        size--;
     }
    
     RedisValue newVal;
     newVal.type = ValueType::HASH;
     newVal.hashVal[field] = val;

     Node *newNode = new Node(key, newVal);
     addToFront(newNode);
     cache[key] = newNode;
     size++;

     return 1;
   }
}

std::string LRUCache::hget(const std::string &key, const std::string &field){
  
   if(cache.count(key)){
        Node* node = cache[key];
        if(node->value.type != ValueType::HASH){
          std::cout<<"for this key type is not list. \n";
          return "";
        }

        if(node->value.hashVal.count(field) == 0){
          std::cout<<"fiels not present"<<std::endl;
          return "";
        }

        removeNode(node);
        addToFront(node);

        return node->value.hashVal.at(field);
   }else{
       std::cout<<"key not present. \n";
       return "";
   }
}

int LRUCache::hdel(const std::string &key, const std::string &field){

    if(cache.count(key)){

        Node* node = cache[key];

        if(node->value.type != ValueType::HASH){
          std::cout<<"for this key, type is not Hash. \n";
          return 0;
        }

        if(node->value.hashVal.count(field) == 0){
          std::cout<<"Feild not found in hash. \n";
          return 0;
        }

        node->value.hashVal.erase(field);

        if(node->value.hashVal.empty()){
          removeNode(node);
          cache.erase(key);
          delete node;
          size--;
        }else{
          removeNode(node);
          addToFront(node);
        }

        return 1;

   }else{
       std::cout<<"key not present. \n";
       return 0;
   }
}

bool LRUCache::hexists(const std::string &key, const std::string &field){

  if(cache.count(key)){

        Node* node = cache[key];

        if(node->value.type != ValueType::HASH){
          std::cout<<"for this key, type is not hash. \n";
          return false;
        }

        removeNode(node);
        addToFront(node);

        return node->value.hashVal.count(field);

   }else{
       std::cout<<"key not present. \n";
       return false;
   }
}

std::unordered_map<std::string, std::string> LRUCache::hgetall(const std::string &key){

  if(cache.count(key)){

        Node* node = cache[key];

        if(node->value.type != ValueType::HASH){
          std::cout<<"for this key, type is not hash. \n";
          return {};
        }

        removeNode(node);
        addToFront(node);
        return node->value.hashVal;

   }else{
       std::cout<<"key not present. \n";
       return {};
   }
}
   
std::vector<std::string> LRUCache::hkeys(const std::string &key){
  
  std::vector<std::string> result;

  if(cache.count(key)){

        Node* node = cache[key];

        if(node->value.type != ValueType::HASH){
          std::cout<<"for this key, type is not hash. \n";
          return {};
        }

        for(auto &[field, value] : node->value.hashVal){
          result.push_back(field);
        }

        removeNode(node);
        addToFront(node);

        return result;
        
   }else{
       std::cout<<"key not present. \n";
       return {};
   }
}

std::vector<std::string> LRUCache::hvals(const std::string &key){

  std::vector<std::string> result;

  if(cache.count(key)){

        Node* node = cache[key];

        if(node->value.type != ValueType::HASH){
          std::cout<<"for this key, type is not hash. \n";
          return {};
        }

        for(auto &[field, value] : node->value.hashVal){
          result.push_back(value);
        }

        removeNode(node);
        addToFront(node);

        return result;
        
   }else{
       std::cout<<"key not present. \n";
       return {};
   }
}

int LRUCache::hlen(const std::string &key){

  if(cache.count(key)){

        Node* node = cache[key];

        if(node->value.type != ValueType::HASH){
          std::cout<<"for this key, type is not hash. \n";
          return 0;
        }

        removeNode(node);
        addToFront(node);

        return node->value.hashVal.size();
        
   }else{
       std::cout<<"key not present. \n";
       return 0;
   }
}

