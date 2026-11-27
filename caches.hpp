#include <list>
#include <unordered_map>
#pragma once

namespace Caches {
struct get_result
{
    bool found;
    int key;
};

class FIFOCache
{
    std::unordered_map<int, std::list<int>::iterator> map;
    std::list<int> order;
    int capacity;
    void add_file(int file);

  public:
    FIFOCache(int capacity);
    get_result get_file(int file);
};

class LRUCache
{
    std::unordered_map<int, std::list<int>::iterator> map;
    std::list<int> order;
    int capacity;
    void add_file(int file);

  public:
    LRUCache(int capacity);
    get_result get_file(int file);
};
} // namespace Caches
