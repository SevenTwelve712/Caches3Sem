#include "caches.hpp"
#include <chrono>
#include <stdexcept>
#include <thread>

Caches::FIFOCache::FIFOCache(int capacity_)
    : capacity(capacity_), map(capacity_), order() {
  if (capacity <= 0) {
    throw std::invalid_argument("Capacity must be positive");
  }
}
Caches::LRUCache::LRUCache(int capacity_)
    : capacity(capacity_), map(capacity_), order() {
  if (capacity <= 0) {
    throw std::invalid_argument("Capacity must be positive");
  }
}

void Caches::FIFOCache::add_file(int file) {
  using clock = std::chrono::steady_clock;
  auto deadline = clock::now() + std::chrono::milliseconds(20);
  auto start = clock::now();
  if (order.size() == capacity) {
    map.erase(order.back());
    order.pop_back();
  }

  order.push_front(file);
  map[file] = order.begin();

  std::this_thread::sleep_until(deadline);
}

void Caches::LRUCache::add_file(int file) {
  using clock = std::chrono::steady_clock;
  auto deadline = clock::now() + std::chrono::milliseconds(20);

  if (order.size() == capacity) {
    map.erase(order.back());
    order.pop_back();
  }

  order.push_front(file);
  map[file] = order.begin();

  std::this_thread::sleep_until(deadline);
}

int Caches::FIFOCache::get_file(int file) {

  using clock = std::chrono::steady_clock;
  auto deadline = clock::now() + std::chrono::milliseconds(1);
  if (map.find(file) == map.end()) {
    add_file(file);
  }

  return *map[file];

  std::this_thread::sleep_until(deadline);
}

int Caches::LRUCache::get_file(int file) {
  using clock = std::chrono::steady_clock;
  auto deadline = clock::now() + std::chrono::milliseconds(1);

  auto it = map.find(file);

  // промах
  if (it == map.end()) {
    add_file(file);
    return *order.begin();
  }

  // логика LRU кэша
  else if (it->second != order.begin()) {
    order.splice(order.begin(), order, it->second);
  }
  return *order.begin();
  std::this_thread::sleep_until(deadline);
}
