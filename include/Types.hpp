#pragma once
#include <cstdint>

using OrderId  = uint64_t;
using Price    = uint64_t;  // Fixed-point ticks (e.g., $100.50 -> 10050)
using Quantity = uint32_t;

enum class Side : uint8_t {
    Buy,
    Sell
};

enum class OrderType : uint8_t {
    Limit,
    Market
};

struct Trade {
    OrderId buyOrderId;
    OrderId sellOrderId;
    Price price;
    Quantity quantity;
};