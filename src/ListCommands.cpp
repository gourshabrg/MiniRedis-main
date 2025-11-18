

#include"./LRUCache.hpp"

#include<iostream>
#include<string>
#include<list>

int LRUCache::lpush(const std::string &key, const std::string &value){
   if(cache.count(key)){
      Node* node = cache[key];

      if(node->value.type != ValueType::LIST){
        std::cout<<"for this key type is not list. \n";
        return 0;
      }
      
      node -> value.listVal.push_front(value);

      removeNode(node);
      addToFront(node);

      return node->value.listVal.size();
    
   }else{

     if(size >= capacity){
        Node *lru = tail -> prev;
        removeNode(lru);
        cache.erase(lru -> key);
        delete lru;
        size--;
     }
    
    
     RedisValue newVal;
     newVal.type = ValueType::LIST;
     newVal.listVal.push_front(value);

     Node *newNode = new Node(key, newVal);
     addToFront(newNode);
     cache[key] = newNode;
     size++;
     return 1;
   }
}


int LRUCache::rpush(const std::string &key, const std::string &value){
   if(cache.count(key)){
      Node* node = cache[key];

      if(node->value.type != ValueType::LIST){
        std::cout<<"for this key type is not list. \n";
        return 0;
      }
      
      node -> value.listVal.push_back(value);

      removeNode(node);
      addToFront(node);

      return node->value.listVal.size();
    
   }else{

     if(size >= capacity){
        Node *lru = tail -> prev;
        removeNode(lru);
        cache.erase(lru -> key);
        delete lru;
        size--;
     }
    
     RedisValue newVal;
     newVal.type = ValueType::LIST;
     newVal.listVal.push_back(value);

     Node *newNode = new Node(key, newVal);
     addToFront(newNode);
     cache[key] = newNode;
     size++;
     return 1;
   }
}

  
bool LRUCache::rpop(const std::string &key){

   if(cache.count(key)){
      Node* node = cache[key];

      if(node->value.type != ValueType::LIST){
        std::cout<<"for this key type is not list. \n";
        return false;
      }
      
      if(node->value.listVal.empty()){
        std::cout<<"List is empty. \n";
        return false;
      }
      
      std::cout<<node->value.listVal.back()<<std::endl;
      node -> value.listVal.pop_back();

      if(node->value.listVal.empty()){
        removeNode(node);
        cache.erase(key);
        delete node;
        size--;
      }else{
        removeNode(node);
        addToFront(node);
      }

      return true;
    
   }else{
    
     std::cout<<key<<" : doesn't present \n";
     return false;
   }
}

bool LRUCache::lpop(const std::string &key){
   if(cache.count(key)){
      Node* node = cache[key];

      if(node->value.type != ValueType::LIST){
        std::cout<<"for this key type is not list. \n";
        return false;
      }
      
      if(node->value.listVal.empty()){
        std::cout<<"List is empty. \n";
        return false;
      }
      
      std::cout<<node->value.listVal.front()<<std::endl;
      node -> value.listVal.pop_front();

     if(node->value.listVal.empty()){
        removeNode(node);
        cache.erase(key);
        delete node;
        size--;
      }else{
        removeNode(node);
        addToFront(node);
      }

      return true;

   }else{
    
     std::cout<<key<<" : doesn't present \n";
     return false;
   }
}

std::vector<std::string> LRUCache::lrange(const std::string &key, int start, int end){

    std::vector<std::string> result;

     if(cache.count(key)){
      Node* node = cache[key];

      if(node->value.type != ValueType::LIST){
        std::cout<<"for this key type is not list. \n";
        return result;
      }

      int size = node->value.listVal.size();
      
      if(size == 0){
        std::cout<<"List is empty. \n";
        return result;
      }
      
      
      if(start < 0) start = size + start;
      if(end < 0) end = size + end;
      start = std::max(0, start);
      end = std::min(end, size-1);
      
      if(start > end) return result;

      int index = 0;
      for(auto const &val : node->value.listVal){
        if(index>=start && index<=end){
            result.push_back(val);
        }else if(index>end){
            break;
        }
        index++;
      }
      
      removeNode(node);
      addToFront(node);

      return result;
    
   }else{
    
     std::cout<<key<<": doesn't present \n";
     return result;
   }
}