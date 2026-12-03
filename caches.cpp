#include "caches.hpp"
#include <list>
#include <stdexcept>

Caches::BaseCache::BaseCache(size_t capacity_)
    : map(capacity_),
      order(capacity_),
      capacity(capacity_)
{
    if (capacity_ == 0) {
        throw std::invalid_argument("Capacity must be positive");
    }
}

void Caches::BaseCache::add_file(int file)
{
    if (order.size() == capacity) {
        map.erase(order.back());
        order.pop_back();
    }

    order.push_front(file);
    map[file] = order.begin();
}

Caches::get_result Caches::BaseCache::get_file(int file)
{
    auto it = map.find(file);
    if (it != map.end()) {
        auto val = *it->second;
        on_hit(it->second);
        return {true, std::move(val)};
    }
    add_file(file);
    return {false, *order.begin()};
}

void Caches::BaseCache::move_to_front(std::list<int>::iterator &it)
{
    if (it != order.begin()) {
        order.splice(order.begin(), order, it);
    }
}

void Caches::LRUCache::on_hit(std::list<int>::iterator it)
{
    move_to_front(it);
}

const std::list<int> &Caches::BaseCache::get_state() const
{
    return order;
}
