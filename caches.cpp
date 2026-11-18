#include "caches.hpp"

Caches::FIFOCache::FIFOCache(size_t capacity_)
    : capacity(capacity_), order(), map(capacity_) {};

void Caches::FIFOCache::add_file(int file) {
  if (order.size() == capacity) {
    order.pop_back();
  }

  order.push_front(file);
  map[file] = order.begin();
}

int Caches::FIFOCache::get_file(int file) {
  if (map.find(file) == map.end()) {
    add_file(file);
  }

  return *map[file];
}

// TODO: write LRU
Caches::LRUCache::LRUCache(size_t capacity_) : FIFOCache(capacity_) {};

int Caches::LRUCache::get_file(int file) {
  const auto &it = map.find(file);
  if (it == map.end()) {
    add_file(file);
  }

  else if (it != map.begin()) {
    map[*order.begin()] = const_cast<std::list::<int>::iterator>(it);
    map[it->second] = order.begin();

    order.splice(order.begin(), order, it);
  }
}
