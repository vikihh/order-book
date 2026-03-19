#include "order_book.hpp"
#include <cassert>
#include <iostream>

void testAddBid() {
    OrderBook orderBook;
    Order buy = {2, 101, Side::BUY, 2, 10};
    orderBook.addOrder(buy);
    assert(orderBook.sizeBids()==1);
}

void testAddAsk() {
    OrderBook orderBook;
    Order sell = {2, 101, Side::SELL, 2, 10};
    orderBook.addOrder(sell);
    assert(orderBook.sizeAsks()==1);
}

void testCancelBid() {
    OrderBook orderBook;
    Order buy = {2, 101, Side::BUY, 2, 10};
    orderBook.addOrder(buy);
    orderBook.cancelOrder(2);
    assert(orderBook.sizeBids()==0);
}

void testCancelAsk() {
    OrderBook orderBook;
    Order sell = {2, 101, Side::SELL, 2, 10};
    orderBook.addOrder(sell);
    orderBook.cancelOrder(2);
    assert(orderBook.sizeAsks()==0);
}

void testCancelOrderDoesntExist() {
    OrderBook orderBook;
    Order sell = {2, 101, Side::SELL, 2, 10};
    orderBook.addOrder(sell);
    assert(!orderBook.cancelOrder(0));
}

void testSimpleMatch() {
    OrderBook orderBook;
    Order sell = {1, 100, Side::SELL, 1, 10};
    Order buy = {2, 101, Side::BUY, 2, 10};
    orderBook.addOrder(sell);
    auto trades = orderBook.addOrder(buy);
    assert(trades.size()==1);
    assert(trades.begin()->buyOrderId == 2);
    assert(trades.begin()->price == 100);
}

void testSimpleMatch2() {
    OrderBook orderBook;
    Order sell = {1, 100, Side::SELL, 1, 10};
    Order buy = {2, 101, Side::BUY, 2, 10};
    orderBook.addOrder(buy);
    auto trades = orderBook.addOrder(sell);
    assert(trades.size()==1);
    assert(trades.begin()->buyOrderId == 2);
    assert(trades.begin()->price == 101);
}

void testSimpleMatch3() {
    OrderBook orderBook;
    Order sell = {1, 100, Side::SELL, 1, 10};
    Order buy2 = {2, 100, Side::BUY, 1, 10};
    Order buy = {3, 101, Side::BUY, 2, 10};
    orderBook.addOrder(buy);
    orderBook.addOrder(buy2);
    auto trades = orderBook.addOrder(sell);
    assert(trades.size()==1);
    assert(trades.begin()->buyOrderId == 3);
    assert(trades.begin()->price == 101);
}

void testPartialFill() {
    OrderBook orderBook;
    Order sell = {1, 100, Side::SELL, 1, 5};
    Order buy = {2, 101, Side::BUY, 2, 10};
    orderBook.addOrder(sell);
    auto trades = orderBook.addOrder(buy);
    assert(trades.begin()->quantity == 5);
}

void testMultipleMathces() {
    OrderBook orderBook;
    Order sell = {1, 100, Side::SELL, 1, 5};
    Order sell2 = {2, 100, Side::SELL, 2, 7};
    Order buy = {2, 101, Side::BUY, 2, 10};
    orderBook.addOrder(sell);
    orderBook.addOrder(sell2);
    auto trades = orderBook.addOrder(buy);
    assert(trades.size()==2);
    assert(orderBook.sizeAsks()==1);
}

void testNoMatch() {
    OrderBook orderBook;
    Order sell = {1, 100, Side::SELL, 1, 5};
    Order buy = {2, 99, Side::BUY, 2, 10};
    orderBook.addOrder(sell);
    auto trades = orderBook.addOrder(buy);
    assert(trades.size() == 0);
}

int main()
{
    testAddAsk();
    testAddBid();
    testCancelAsk();
    testCancelBid();
    testCancelOrderDoesntExist();
    std::cout<<"tests adding and canceling pass\n";

    testSimpleMatch();
    testSimpleMatch2();
    testSimpleMatch3();
    testPartialFill();
    testMultipleMathces();
    testNoMatch();
    
    std::cout<<"All tests pass\n";
}