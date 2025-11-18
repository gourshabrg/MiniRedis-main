
#include"../include/Redis.hpp"
#include<iostream>
#include<sstream>
#include<fstream>
#include<thread>


//steady_clock is a monotinic clock different from
// system clock , as it doesn't change but on changing the system time system clock change

//static_cast<type>(expression) -> Used for converting between types when you are sure the conversion is safe at compile time.

Redis::Redis(int capacity) : store(capacity)
{}

void Redis::startTTLThread(){

    std::thread([this](){
        while(!stopFlag){
            std::this_thread::sleep_for(std::chrono::seconds(1));
            cleanExpiredKeys();
        }
    }).detach();
}



void Redis::set(const std::string &key,const RedisValue &value){
    std::lock_guard<std::mutex> lock(mtx);  //this line is used to lock a mutex for thread-safe access to shared data
    store.set(key, value);
    expiry.erase(key);
    std::cout<<"data stored"<<std::endl; 
}


RedisValue Redis::get(const std::string &key){
    std::lock_guard<std::mutex> lock(mtx);
    
    RedisValue it = store.get(key);
    if(it.type == ValueType::NONE){
        std::cout<<"key not exist"<<std::endl;
        return RedisValue{};
    }

    auto exp = expiry.find(key);

    if(exp != expiry.end() && std::chrono::steady_clock::now() > exp -> second){
        store.remove(key);
        expiry.erase(key);
        std::cout<<"key expired"<<std::endl;
        return RedisValue{};
    }

    return it;
}


bool Redis::del(const std::string &key){
    std::lock_guard<std::mutex> lock(mtx);

    bool existed = store.remove(key); //returns 1 if existed and deleted else returns 0
    expiry.erase(key);

    if(existed){
        std::cout<<"1"<<std::endl;
    }else{
        std::cout<<"0"<<"\n";
    }
    
    return existed;
    
}


bool Redis::expire(const std::string &key, int seconds){
     std::lock_guard<std::mutex> lock(mtx);

     auto it = store.get(key);
     if(it.type != ValueType::NONE){
        expiry[key] = std::chrono::steady_clock::now() + std::chrono::seconds(seconds);
        std::cout<<"done\n";
        return true;
     } else {
        std::cout<<"key not present \n";
        return false;
     }


}


int Redis::ttl(const std:: string &key){ //time to live
    std::lock_guard<std::mutex> lock(mtx);

    if(store.get(key).type == ValueType::NONE)
    return -2;

    if(expiry.find(key) == expiry.end())
    return -1;

    auto currentTime = std::chrono::steady_clock::now();  //returns object
    int remainingTime = std::chrono::duration_cast<std::chrono::seconds>(expiry[key] - currentTime).count();  //.count to get the integer seconds, if it expires in 10.78 then we get 10;
    if(remainingTime > 0) 
    return remainingTime;
    else 
    return -2;
} 


void Redis::cleanExpiredKeys(){
    std::lock_guard<std::mutex> lock(mtx);

    auto now = std::chrono::steady_clock::now();
    
    for(auto it = expiry.begin(); it != expiry.end(); ){
         if(it -> second < now){
            store.remove(it -> first);
            it = expiry.erase(it);
         }else{
            it++;
         }
    }
}


void Redis::saveToFile(const std::string &filename){
    std::lock_guard<std::mutex> lock(mtx);
    std::ofstream fout;
    fout.open(filename);

    if(!fout){
        std::cout <<"Failed to open file. \n";
        return;
    }

    auto now = std::chrono::steady_clock::now();

    for(auto &[key, type, value] : store.serialize()){

        auto it = expiry.find(key);

        if(it != expiry.end()){

            if(now > it -> second)
            continue;

            auto secondLeft = std::chrono::duration_cast<std::chrono::seconds>(it->second - now).count();
            time_t expireAt = std::time(nullptr) + secondLeft;

            fout<<key<<"\t"<<static_cast<int>(type)<<"\t"<<value<<"\t"<<expireAt<<std::endl;
             
        }else{
            fout<<key<<"\t"<<static_cast<int>(type)<<"\t"<<value<<"\t"<<"-1"<<std::endl;
        }
    }

    std::cout<<"Done"<<std::endl;

}


void Redis::loadFromFile(const std::string &filename){

    std::lock_guard<std::mutex> lock(mtx);

    std::ifstream fin;
    fin.open(filename);

    if(!fin.is_open()){
        std::cout<<"Failed to open the file."<<std::endl;
        return;
    }

    store.clear();
    expiry.clear();

    std::string line;

    while(std::getline(fin, line)){

        std::istringstream iss(line);

        std::string key, typeStr, valueStr, expireStr;

        std::getline(iss, key, '\t');
        std::getline(iss, typeStr, '\t');
        std::getline(iss, valueStr, '\t');
        std::getline(iss, expireStr, '\t');

        try{

            int typeInt = std::stoi(typeStr);
            ValueType type = static_cast<ValueType>(typeInt);
            time_t expireAt = std::stoll(expireStr);

            RedisValue val;

            if(type == ValueType::STRING){
                val = RedisValue(valueStr);
            }else if(type == ValueType::LIST){
                std::list<std::string> lst;
                std::istringstream listStream(valueStr);
                std::string item;
                while(std::getline(listStream, item, ',')){
                    lst.push_back(item);
                }
                val = RedisValue(lst);
            }else if(type == ValueType::HASH){
                std::unordered_map<std::string, std::string> hmap;
                std::istringstream hashStream(valueStr);
                std::string item;
                while(std::getline(hashStream, item, ',')){
                    int pos = item.find('_');
                    if(pos != std::string::npos){
                        std::string f = item.substr(0, pos);
                        std::string v = item.substr(pos + 1);
                        hmap[f] = v;
                    } 
                }
                val = RedisValue(hmap);
            }
            
            store.set(key, val);
            
            if(expireAt != -1){
                time_t now = std::time(nullptr);
                int secondsLeft = static_cast<int>(expireAt - now);
                if(secondsLeft > 0){
                    expiry[key] = std::chrono::steady_clock::now() + std::chrono::seconds(secondsLeft);
                }

            }
        }catch(const std::exception &e){
             std::cerr<<"Failed to parse line:" <<line <<"\nreason:"<< e.what()<<std::endl;
             continue;
        }
    }

    std::cout<<"Data loaded sucessfully"<<"\n";
}

int Redis::append(const std::string &key,const RedisValue &val){
    
    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);

        store.set(key, val); //because we are sure key doen't exist 
        return val.strVal.size();
    }


    bool success = store.append(key, val);
    RedisValue curr = store.get(key);
    if(curr.type != ValueType::STRING){
        return 0;
    }
    return success ? curr.strVal.length() : 0;
    
}

bool Redis::exists(const std::string &key){
    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return false;
    }

    return store.exists(key);
}

bool Redis::incr(const std::string &key, int incrementValue, std::string &newValue){
    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
    }
        
    return store.incr(key, newValue, incrementValue);
    
}

bool Redis::decr(const std::string &key, int decrementValue, std::string &newValue){
    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
    }
        
    return store.decr(key, newValue, decrementValue);
    
}

bool Redis::rename(const std::string &oldkey, const std::string &newkey){
    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(oldkey) && std::chrono::steady_clock::now() > expiry[oldkey]){
        store.remove(oldkey);
        expiry.erase(oldkey);
        return false;
    }

    if(expiry.count(oldkey)){
        expiry[newkey] = expiry[oldkey];
        expiry.erase(oldkey);
    }
        
    return store.rename(oldkey, newkey);
}

int Redis::lpush(const std::string &key, const std::string &val){
    std::lock_guard<std::mutex> lock(mtx);
    
     if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return 0;
    }

    return store.lpush(key,val);
    
}

int Redis::rpush(const std::string &key, const std::string &val){
    std::lock_guard<std::mutex> lock(mtx);
    
     if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return 0;
    }

    return store.rpush(key,val);
    
}

bool Redis::lpop(const std::string &key){
    std::lock_guard<std::mutex> lock(mtx);
    
     if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return false;
    }

    return store.lpop(key);
    
}

bool Redis::rpop(const std::string &key){
    std::lock_guard<std::mutex> lock(mtx);
    
     if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return false;
    }

    return store.rpop(key);
    
}

std::vector<std::string> Redis::lrange(const std::string &key, int start, int end){
     std::lock_guard<std::mutex> lock(mtx);
    
     if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return {};
     }

    return store.lrange(key, start, end);
}


int Redis::hset(const std::string &key, const std::string &field, const std::string &val){
    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return 0;
    }

   
    int success = store.hset(key, field, val);

    return success;

}

std::string Redis::hget(const std::string &key, const std::string &field){

   std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return "Expired";
    }

    std::string value = store.hget(key, field);

    return value;
}

int Redis::hdel(const std::string &key, const std::string &field){

    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return 0;
    }

    int success = store.hdel(key, field);

    return success;
}
bool Redis::hexists(const std::string &key, const std::string &field){

    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return false;
    }

    int success = store.hexists(key, field);

    return success;
}
std::unordered_map<std::string, std::string> Redis::hgetall(const std::string &key){
    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return {};
    }

    auto result = store.hgetall(key);

    return result;
}
std::vector<std::string> Redis::hkeys(const std::string &key){
    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return {};
    }

    auto result = store.hkeys(key);

    return result;
}
std::vector<std::string> Redis::hvals(const std::string &key){

    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return {};
    }

    auto result = store.hvals(key);

    return result;
}
int Redis::hlen(const std::string &key){
    std::lock_guard<std::mutex> lock(mtx);

    if(expiry.count(key) && std::chrono::steady_clock::now() > expiry[key]){
        store.remove(key);
        expiry.erase(key);
        return 0;
    }

    int length = store.hlen(key);

    return length;
}
