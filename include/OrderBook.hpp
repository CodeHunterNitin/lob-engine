#pragma once
#include "Order.hpp"
#include <functional>
#include <list>
#include <map>
#include <optional>
#include <unordered_map>
#include <vector>

class OrderBook {
public:
    bool addOrder(const Order& order);
    bool cancelOrder(OrderId id);

    std::optional<Price> getBestBid() const;
    std::optional<Price> getBestAsk() const;
    size_t getOrderCount() const { return orderLookup_.size(); }

    void printBook(size_t depth = 5) const;

private:
    using OrderList = std::list<Order>;

    struct OrderLocation {
        Side side;
        Price price;
        OrderList::iterator iterator;
    };

    // Bids: highest price first
    std::map<Price, OrderList, std::greater<Price>> bids_;

    // Asks: lowest price first
    std::map<Price, OrderList, std::less<Price>> asks_;

    // Fast OrderId -> exact list position lookup
    std::unordered_map<OrderId, OrderLocation> orderLookup_;
};