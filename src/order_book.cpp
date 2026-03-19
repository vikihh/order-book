#include "order.hpp"
#include "order_book.hpp"
#include <iostream>
#include <vector>

bool OrderBook::isMatch(Order bookside, Order incoming) {
    if (incoming.side == Side::BUY) 
        return  (bookside.price <= incoming.price);
    else
        return  (bookside.price >= incoming.price);
}

std::vector<Trade> OrderBook::addOrder(Order order) {
    std::vector<Trade> trades;
    auto& bookside = (order.side == Side::BUY) ? asks : bids;

    while (order.quantity > 0 &&  !bookside.empty()) {
        int price = bestPrice(order.side);
        Order& orderBookside = *bookside[price].begin();
        
        if (!isMatch(orderBookside, order)) break;
        
        int qty = std::min(order.quantity, orderBookside.quantity);

        trades.push_back({
            (order.side == Side::BUY) ? order.id : orderBookside.id,
            (order.side == Side::SELL) ? order.id : orderBookside.id,
            price,
            qty
        });

        orderBookside.quantity -= qty;
        order.quantity -= qty;

        if (orderBookside.quantity == 0) bookside[price].erase(bookside[price].begin());
        if (bookside[price].empty()) bookside.erase(price);
        if (order.quantity == 0) break;
    }

    if (order.quantity!=0) {
        auto& orderList = (order.side == Side::BUY) ? bids[order.price] : asks[order.price];
        orderList.push_back(order);
        auto it = std::prev(orderList.end());
        idToPosition[order.id] = {order.side, order.price, it};
    }

    return trades;
}

bool OrderBook::cancelOrder(int orderId) {
    if (idToPosition.count(orderId)) {
        OrderPosition position = idToPosition[orderId];
        int price = position.price;
        auto& bookSide = (position.side == Side::SELL) ? asks : bids;
        
        bookSide[price].erase(position.iterator);
        if (bookSide[price].empty())
            bookSide.erase(price);
        idToPosition.erase(orderId);
        
        return true;
    }
    return false;
}

void OrderBook::printBook() {
    std::cout<<"Bids: \n";
    for (auto& [price, orders]:bids){
        for (auto& order : orders){
            std::cout<<order.price<<" "<<order.quantity<<"\n";
        }
    }
    std::cout<<"Asks: \n";
    for (auto& [price, orders]:asks){
        for (auto& order : orders){
            std::cout<<order.price<<" "<<order.quantity<<"\n";
        }
    }
}

bool OrderBook::isEmpty() {
    return (bids.empty() && asks.empty());
}

int OrderBook::bestPrice(Side side) {
    if (side == Side::BUY) {
        if (asks.empty()) return -1;
        return asks.begin()->first;
    }
    else {
        if (bids.empty()) return -1;
        return std::prev(bids.end())->first;
    }
}

int OrderBook::sizeAsks() {
    return asks.size();
}
int OrderBook::sizeBids() {
    return bids.size();
}
