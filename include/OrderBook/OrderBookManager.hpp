#ifndef ORDERBOOK_MANAGER_HPP
#define ORDERBOOK_MANAGER_HPP

#include "Order.hpp"
#include "SymbolOrderBook.hpp"
#include <vector>
#include <memory>

class OrderBookManager
{
public:
    void addOrder(const Order &order);
    void removeOrder(const std::string &instrument, int ticket);
    void modifyOrder(const std::string &instrument, int ticket, int newQuantity);
    double getPrice(const std::string &instrument, char side, int level) const;
    int getTotalQuantity(const std::string &instrument, char side, int level) const;
    std::vector<Order> getOrders(const std::string &instrument, char side) const;

    std::shared_ptr<SymbolOrderBook> getBook(const std::string &instrument);

private:
    std::unordered_map<std::string, std::shared_ptr<SymbolOrderBook>> marketBooks;

    mutable std::mutex marketLock;
};

#endif