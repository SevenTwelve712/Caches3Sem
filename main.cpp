#include "caches.hpp"
#include <vector>

int main() {
  std::vector<int> ppppppiska{1, 2, 3, 4};
  int capacity = 4;

  std::vector<int> test{2, 4, 5, 1, 6};

  Caches::FIFOCache fifo(capacity);
  Caches::LRUCache lru(capacity);

  for (int elem : ppppppiska) {
    fifo.get_file(elem);
    lru.get_file(elem);
  }

  int elem_;
  for (int elem : test) {
    elem_ = fifo.get_file(elem);
    elem_ = lru.get_file(elem);
  }
  return 0;
}
