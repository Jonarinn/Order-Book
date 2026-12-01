#include "../include/lob/types.hpp"

struct Order {
  OrderId id;
  Price price;
  Quantity quantity;
  Side side;
};