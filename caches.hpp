#include <fstream>
#include <list>
#include <unordered_map>

namespace Caches {
class FIFOCache {
  std::unordered_map<std::string, std::list<std::fstream>::iterator> map;
  std::list<std::fstream> order;
  size_t capacity;

public:
  FIFOCache(size_t capacity);
  void add_file(std::fstream file);
  void get_file(std::string filename);
};

class LRUCache {
  std::unordered_map<std::string, std::list<std::fstream>::iterator> map;
  std::list<std::fstream> order;
  size_t capacity;

public:
  LRUCache(size_t capacity);
  void add_file(std::fstream file);
  void get_file(std::string filename);
};
} // namespace Caches
