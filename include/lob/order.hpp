#pragma once

#include "lob/intrusive_list.hpp"
#include "types.hpp"

namespace lob {
struct Order {
  OrderId id;
  Price price;
  Qty quantity;
  Side side;

  // this is the listhook for the intrusive free list
  ListHook Hook;
};
} // namespace lob
