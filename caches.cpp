#include "caches.hpp"
#include <stdexcept>

Caches::FIFOCache::FIFOCache(int capacity_)
    : capacity(capacity_),
      map(capacity_),
      order()
{
    if (capacity <= 0) {
        throw std::invalid_argument("Capacity must be positive");
    }
}
Caches::LRUCache::LRUCache(int capacity_)
    : capacity(capacity_),
      map(capacity_),
      order()
{
    if (capacity <= 0) {
        throw std::invalid_argument("Capacity must be positive");
    }
}

void Caches::FIFOCache::add_file(int file)
{
    if (order.size() == capacity) {
        map.erase(order.back());
        order.pop_back();
    }

    order.push_front(file);
    map[file] = order.begin();
}

void Caches::LRUCache::add_file(int file)
{
    if (order.size() == capacity) {
        map.erase(order.back());
        order.pop_back();
    }

    order.push_front(file);
    map[file] = order.begin();
}

Caches::get_result Caches::FIFOCache::get_file(int file)
{
    get_result res;

    if (map.find(file) == map.end()) {
        add_file(file);
        res.found = false;
    }
    res.key = *map[file];

    return res;
}

Caches::get_result Caches::LRUCache::get_file(int file)
{
    get_result res;

    auto it = map.find(file);

    // промах
    if (it == map.end()) {
        add_file(file);
        res.found = false;
    }

    // логика LRU кэша
    else if (it->second != order.begin()) {
        order.splice(order.begin(), order, it->second);
    }
    res.key = *order.begin();
    return res;
}
