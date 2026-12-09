#pragma once

#include "intrusive_list.hpp"
#include "order.hpp"
#include "types.hpp"
#include <cstddef>
#include <memory>

namespace lob {

class OrderBook {
public:
  explicit OrderBook(std::size_t initial_capacity = 100'000);

  void add_limit_order(OrderId id, Side side, Price price, Qty qty);
  bool cancel_order(OrderId id);

private:
  Order find_order(OrderId id);
  std::unique_ptr<Order[]> order_pool{nullptr};
  IntrusiveList<Order, offsetof(Order, Hook)> orders;
};
} // namespace lob
