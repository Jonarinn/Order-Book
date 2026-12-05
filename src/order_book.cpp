#include "lob/order_book.hpp"

#include <stdexcept>

namespace lob {

OrderBook::OrderBook(std::size_t initial_capacity) {
  if (initial_capacity == 0) {
    throw std::invalid_argument("initial_capacity must be greater than 0");
  }
}

} // namespace lob
