#include <list>
#include <unordered_map>
#pragma once

namespace Caches {
struct get_result
{
    bool found;
    int key;
};

class BaseCache
{
    std::unordered_map<int, std::list<int>::iterator> map;
    std::list<int> order;
    size_t capacity;

    void add_file(int file);
    virtual void on_hit(std::list<int>::iterator it) {};

  protected:
    void move_to_front(std::list<int>::iterator &it);

  public:
    BaseCache(size_t capacity_);
    virtual ~BaseCache() = default;

    get_result get_file(int file);
    const std::list<int> &get_state() const;
};

class FIFOCache : public BaseCache
{
  public:
    using BaseCache::BaseCache;
};

class LRUCache : public BaseCache
{
    void on_hit(std::list<int>::iterator it) override;

  public:
    using BaseCache::BaseCache;
};
} // namespace Caches
