#include "OrderBook.hpp"
#include <iostream>

bool OrderBook::addOrder(const Order& order) {
    // TODO (Hand-code):
    // 1. Reject duplicate order.id if already in orderLookup_
    // 2. Push order to bids_[order.price] or asks_[order.price]
    // 3. Store {order.side, order.price, std::prev(list.end())} in orderLookup_
    if(order.remaining==0 || orderLookup_.contains(order.id)){
        return false;
    }
    OrderList& level=(order.side==Side::Buy)?bids_[order.price]:asks_[order.price];
    level.push_back(order);
    auto it=std::prev(level.end());
    orderLookup_.emplace(order.id,OrderLocation{order.side,order.price,it});
    return true;

}

bool OrderBook::cancelOrder(OrderId id) {
    // TODO (Hand-code):
    // 1. Find id in orderLookup_ (return false if not found)
    // 2. Erase iterator from the price level's std::list
    // 3. If the std::list at that price is now empty, erase price from bids_/asks_
    // 4. Erase id from orderLookup_
    auto it=orderLookup_.find(id);
    if(it==orderLookup_.end())return false;
    const OrderLocation& loc=it->second;
    if(loc.side==Side::Buy){
        auto level_it=bids_.find(loc.price); //list inside the bid_[loc.price];
        level_it->second.erase(loc.iterator);
        if(level_it->second.empty()){
            bids_.erase(level_it);
        }
    }
    if(loc.side==Side::Sell){
        auto level_it=asks_.find(loc.price); //list inside the bid_[loc.price];
        level_it->second.erase(loc.iterator);
        if(level_it->second.empty()){
            asks_.erase(level_it);
        }
    }
    orderLookup_.erase(it);
    return true;
}
    
std::optional<Price> OrderBook::getBestBid() const {
    if (bids_.empty()) return std::nullopt;
    return bids_.begin()->first;
}

std::optional<Price> OrderBook::getBestAsk() const {
    if (asks_.empty()) return std::nullopt;
    return asks_.begin()->first;
}

void OrderBook::printBook(size_t depth) const {
    std::cout << "=== ORDER BOOK (Active Orders: " << orderLookup_.size() << ") ===\n";
    std::cout << "--- ASKS (Lowest First) ---\n";
    size_t count = 0;
    for (const auto& [price, orders] : asks_) {
        if (count++ >= depth) break;
        Quantity totalQty = 0;
        for (const auto& o : orders) totalQty += o.remaining;
        std::cout << "  Price: " << price << " | Qty: " << totalQty
                  << " (" << orders.size() << " orders)\n";
    }

    std::cout << "--- BIDS (Highest First) ---\n";
    count = 0;
    for (const auto& [price, orders] : bids_) {
        if (count++ >= depth) break;
        Quantity totalQty = 0;
        for (const auto& o : orders) totalQty += o.remaining;
        std::cout << "  Price: " << price << " | Qty: " << totalQty
                  << " (" << orders.size() << " orders)\n";
    }
    std::cout << "===================================\n";
}