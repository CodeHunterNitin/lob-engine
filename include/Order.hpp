#pragma once
#include "Types.hpp"

struct Order {
    OrderId id;
    Side side;
    OrderType type;
    Price price;
    Quantity quantity;
    Quantity remaining;
};