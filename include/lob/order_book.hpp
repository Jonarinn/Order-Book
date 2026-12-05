#pragma once

#include "order.hpp"
#include "types.hpp"
#include <cstddef>

namespace lob {

class OrderBook {
public:
  explicit OrderBook(std::size_t initial_capacity = 100'000);

  void add_limit_order(OrderId id, Side side, Price price, Qty qty);
  bool cancel_odrer(OrderId id);

private:
  Order find_order(OrderId id);
};
} // namespace lob
