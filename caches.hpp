#include <list>
#include <unordered_map>
#pragma once

namespace Caches {
class FIFOCache {
  std::unordered_map<int, std::list<int>::iterator> map;
  std::list<int> order;
  int capacity;
  void add_file(int file);

public:
  FIFOCache(int capacity);
  int get_file(int file);
};

class LRUCache {
  std::unordered_map<int, std::list<int>::iterator> map;
  std::list<int> order;
  int capacity;
  void add_file(int file);

public:
  LRUCache(int capacity);
  int get_file(int file);
};
} // namespace Caches
