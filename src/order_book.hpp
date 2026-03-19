#pragma once
#include <list>
#include <map>
#include <unordered_map>
#include <vector>
#include "order.hpp"
class OrderBook {
    public:
        std::vector<Trade> addOrder(Order order);
        bool cancelOrder(int orderId);
        void printBook();
        bool isEmpty();
        int bestPrice(Side side);
        bool isMatch(Order bookside, Order incoming);
        int sizeAsks();
        int sizeBids();
    private:
        std::map<int, std::list<Order>> bids;
        std::map<int, std::list<Order>> asks;
        std::unordered_map<int, OrderPosition> idToPosition;
};