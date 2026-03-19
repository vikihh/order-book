#pragma once
#include <cstdint>
#include <list>
enum class Side {
    BUY,
    SELL
};
struct Order {
    int id;
    int price;
    Side side;
    uint64_t timestamp;
    int quantity;
};
struct OrderPosition {
    Side side;
    int price;
    std::list<Order>::iterator iterator;
};
struct Trade {
    int buyOrderId;
    int sellOrderId;
    int price;
    int quantity;
};