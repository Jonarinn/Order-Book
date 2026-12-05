#pragma once

#include "types.hpp"

namespace lob {
struct Order {
  OrderId id;
  Price price;
  Qty quantity;
  Side side;
};
} // namespace lob
