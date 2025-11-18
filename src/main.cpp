#include"../include/Redis.hpp"
#include<iostream>
#include<sstream>
#include<thread>
using namespace std;



int main(){

    Redis redis(100);
    redis.loadFromFile("data.txt");
    redis.startTTLThread();
 
    // std::this_thread::sleep_for(std::chrono::minutes(5));
 
    string input;
    cout<<"miniRedis CLI:"<<endl;
    cout<<"You can set key val, get value for key etc..."<<endl;

    while(true){
        getline(cin, input);
        istringstream iss(input);
        string command, key, val;
        iss>>command>>key;

        for(auto &c : command) c = std::toupper(c);

        if(command == "SET"){
            iss>>val;
            RedisValue value(val);
            redis.set(key, value);
        }else if(command == "GET"){
            auto result = redis.get(key);
            if(result.type == ValueType::STRING){
               cout<<result.strVal<<endl;
            }else if(result.type == ValueType::LIST){
                cout<<"[";
                int size = result.listVal.size();
                int i = 0;
                for(auto &val : result.listVal){
                    cout<<val;
                    if(i != size - 1)
                    cout<<", ";
                    i++;
                }
                cout<<"]"<<endl;
            }else if(result.type == ValueType::HASH){
                cout<<"[\n";
                for(auto &[field, val] : result.hashVal){
                    cout<<field<<" "<<val<<endl;
                }
                cout<<"]"<<endl;
            }else if(result.type == ValueType::NONE){
                cout<<"null"<<endl;
            }
            
        }else if(command == "DEL"){
            redis.del(key);
        }else if(command == "EXPIRE"){
            int seconds;
            iss>>seconds;
            redis.expire(key, seconds);
        }else if(command == "APPEND"){
            iss>>val;
            RedisValue value(val);
            int newLength = redis.append(key, value);
            cout<<"New Length: "<<newLength<<endl;
        }else if(command == "EXISTS"){
            bool exist = redis.exists(key);
            cout<<(exist ? "1" : "0")<<"\n";
        }else if(command == "TTL"){
            int t = redis.ttl(key);
            cout<<t<<endl;
        }else if(command == "EXIT"){
            redis.saveToFile("data.txt");
            redis.saveToFile("backup.txt");
            cout<<"Data saved. Exiting.... \n";
            redis.stopFlag = true;
            break;
        }else if(command == "INCR"){
            std::string newVal;
            if(redis.incr(key,1, newVal)){
                cout<<newVal<<"\n";
            }else{
                std::cout<<"Error value is not integer"<<endl;
            }
        }else if(command == "DECR"){
            std::string newVal;
            if(redis.decr(key,1, newVal)){
                cout<<newVal<<"\n";
            }else{
                std::cout<<"Error value is not integer"<<endl;
            }
        }else if(command == "RENAME"){
            
            iss>>val;
            string newkey = val;

            bool success = redis.rename(key, newkey);
            cout<<(success ? "Renamed successfully." : "Rename failed.")<<endl;

        }else if(command == "LPUSH"){
              iss>>val;
              int length = redis.lpush(key, val);
              cout<<length<<endl;
        }else if(command == "RPUSH"){
              iss>>val;
              int length = redis.rpush(key, val);
              cout<<length<<endl;
        }else if(command == "LPOP"){
              int success = redis.lpop(key);
              cout<<(success ? "poped from front successfully." : "Either key not present or type is not list.")<<endl;
        }else if(command == "RPOP"){
              int success = redis.rpop(key);
              cout<<(success ? "poped from back successfully." : "Either key not present or type is not list.")<<endl;
        }else if(command == "LRANGE"){
              int start, end;
              iss>>start>>end;
              auto result = redis.lrange(key,start,end);
              for(auto &val : result){
                cout<<val<<" ";
              }
              cout<<endl;
        }else if(command == "HSET"){
              string field, value;
              iss>>field>>value;
              int success = redis.hset(key, field, value);
              std::cout<<success<<"\n";
        }else if(command == "HGET"){
              string field;
              iss>>field;
              string value = redis.hget(key, field);
              std::cout<<value<<"\n";
        }else if(command == "HDEL"){
              string field;
              iss>>field;
              int success = redis.hdel(key, field);
              std::cout<<success<<"\n";
        }else if(command == "HEXISTS"){
              string field;
              iss>>field;
              bool exists = redis.hexists(key, field);
              std::cout<<(exists ? "true" : "false")<<"\n";
        }else if(command == "HGETALL"){
              auto result = redis.hgetall(key);
              for(auto &[field,value] : result){
                std::cout<<field<<" "<<value<<"\n";
              }
        }else if(command == "HKEYS"){
              auto keys = redis.hkeys(key);
              for(auto &key : keys){
                cout<<key<<" ";
              }
              cout<<endl;
        }else if(command == "HVALS"){
              auto vals = redis.hvals(key);
              for(auto &val : vals){
                cout<<val<<" ";
              }
              cout<<endl;
        }else if(command == "HLEN"){
              int length = redis.hlen(key);
              cout<<length<<endl;
        }else if(command == "LOAD"){

            string fileToLoad = "data.txt";

            if(!key.empty()){
                fileToLoad = key;
            }

            redis.loadFromFile(fileToLoad);

            if(fileToLoad == "backup.txt")
                cout<<"Last in memory data loaded from backup.txt file"<<endl;
            else    
                cout<<"Data loaded from "<<fileToLoad<<endl;

        }else if(command == "SAVE"){
             string target = "data.txt";
             if(!key.empty()){
                target = key;
             }
             redis.saveToFile(target);
             cout<<"Data saved to "<<target<<endl;
        }else if(command == "HELP"){
             cout<<"Available commands:\nSET key value\nGET key\nDEL key\nEXPIRE key seconds\n"
                <<"APPEND key value\nEXISTS key\nTTL key\nINCR key\nDECR key\nRENAME old new\n"
                <<"LPUSH key value\nRPUSH key value\nLPOP key\nRPOP key\nLRANGE key start end\n"
                <<"HSET key field value\nHGET key field\nHDEL key field\nHEXISTS key field\nHGETALL key\nHKEYS key\n HVALS key\n HLEN key"
                <<"SAVE [filename]\nLOAD [filename]\nEXIT\n";
        }else{
            cout<<"Unknowwn command"<<endl;
        }
    }

    
}
