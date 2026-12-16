#include "OrderBook.hpp"
#include <iostream>

int main() {
    OrderBook book;

    book.addOrder({1, Side::Buy,  OrderType::Limit, 10000, 50, 50});
    book.addOrder({2, Side::Buy,  OrderType::Limit, 10050, 30, 30});
    book.addOrder({3, Side::Sell, OrderType::Limit, 10100, 40, 40});
    book.addOrder({4, Side::Sell, OrderType::Limit, 10150, 25, 25});

    book.printBook();
    return 0;
}