#ifndef TYPES_H

#define TYPES_H

#include <cstdint>
typedef int64_t Price;
typedef int64_t Quantity;

typedef int64_t OrderId;
enum class Side : uint8_t { Buy, Sell };

#endif
