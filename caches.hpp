#include <list>
#include <unordered_map>

namespace Caches {
class FIFOCache {
protected:
  std::unordered_map<int, std::list<int>::iterator> map;
  std::list<int> order;
  size_t capacity;
  void add_file(int file);

public:
  FIFOCache(size_t capacity);
  int get_file(int file);
};

class LRUCache : FIFOCache {
public:
  LRUCache(size_t capacity);
  int get_file(int file);
};
} // namespace Caches
