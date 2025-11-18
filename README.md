# MiniRedis - A Lightweight In-Memory Key-Value Store

**MiniRedis** is a simplified, in-memory key-value store inspired by Redis, built entirely in C++. This project demonstrates core systems programming concepts like custom data structures, multithreading, persistence, and memory management. It replicates essential Redis features like key-value storage with multiple types, TTL-based expiration, LRU eviction, persistence, and concurrency, all without external libraries.

---

## 🚀 Features

### 1. Multiple Data Types

- **STRING**: Standard string key-value pair.
- **LIST**: Doubly linked list supporting `LPUSH`, `RPUSH`, `LPOP`, `RPOP`, `LRANGE`.
- **HASH**: Key-value mappings like dictionaries. Supports `HSET`, `HGET`, `HDEL`, `HGETALL`, `HKEYS`, `HVALS`, `HLEN`, `HEXISTS`.

### 2. LRU Cache

- Maintains least recently used keys.
- Evicts keys when memory threshold is exceeded.

### 3. Expiration (TTL)

- `EXPIRE` sets a timeout on keys.
- `TTL` shows remaining time.
- Background thread checks and deletes expired keys.

### 4. Persistence

- `saveToFile(filename)` to persist store.
- `loadFromFile(filename)` to restore state.

### 5. Atomic Operations

- `INCR` and `DECR` for integer-like string values.
- Thread-safe operations using mutex.

### 6. Key Management

- Commands like `APPEND`, `DEL`, `EXISTS`, `RENAME`, etc.

---

## 🧠 Architecture Overview

### Modules

- **Redis.hpp**: Central command handler.
- **RedisValue.hpp**: Custom variant-like structure to support multiple types.
- **LRUCache.hpp**: LRU eviction logic.

### Key Data Structures

- `unordered_map`: Primary storage.
- `list`: For LRU & list operations.
- `unordered_map<string, chrono::time_point>`: For TTL management.
- `mutex`, `atomic`: For thread synchronization.

---

## 🧪 Sample Code

```cpp
Redis redis(100);  // Max keys for LRU
redis.set("name", "Ravindra");
redis.expire("name", 15);  // 15 seconds TTL
std::cout << redis.get("name").strVal << std::endl;
```

---

## 🛠️ Compilation

```bash
g++ main.cpp Redis.cpp LRUCache.cpp -o miniredis -pthread -std=c++17
```

---

---

## 🌱 Learning Outcomes

### 💡 C++ Concepts

- RAII, `std::mutex`, `std::atomic`
- STL mastery (unordered_map, list, etc.)
- File I/O & Serialization techniques

### 💡 Multithreading

- Background thread using `std::thread`
- Shared data safety with mutex/atomic
- Clean thread shutdown

### 💡 Redis Internals

- Subset of real Redis commands simulated
- Key parsing and execution logic
- Efficient data representation
