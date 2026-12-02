#pragma once

#include "types.hpp"
#include <cstddef>

namespace lob {

struct Order {
  OrderId id;
  Price price;
  Qty quantity;
  Side side;
};

class OrderBook {
public:
  explicit OrderBook(std::size_t initial_capacity = 100'000);

  void add_limit_order(OrderId id, Side side, Price price, Qty qty);
  bool cancel_odrer(OrderId id);

private:
  Order find_order(OrderId id);
};
} // namespace lob
