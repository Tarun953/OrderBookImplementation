#ifndef ORDER_BOOK_HPP
#define ORDER_BOOK_HPP

#include "OrderBook/Order.hpp"
#include "OrderBook/PriceLevel.hpp"
#include <functional>
#include <vector>
#include <list>
#include <map>
#include <mutex>

class SymbolOrderBook
{
public:
    std::function<void(const Order &)> onOrderAdded;
    std::function<void(int ticket, int oldAmount, int newAmount)> onOrderModified;
    std::function<void(int ticket)> onOrderRemoved;

    void add(const Order &entry);
    void remove(int ticket);
    void modify(int ticket, int newAmount);

    double queryPrice(char side, int depth) const;
    int queryVolume(char side, int depth) const;
    std::vector<Order> getOrdersBySide(char side) const;

private:
    struct OrderLocator
    {
        std::list<Order>::iterator position;
        double price;
        char side;
    };

    std::map<double, PriceLevel, std::greater<double>> bids;
    std::map<double, PriceLevel, std::less<double>> asks;

    std::unordered_map<int, OrderLocator> registry;

    mutable std::mutex bookLock;

    template <typename MapType>
    void addOrderToMap(MapType &map, const Order &entry);

    template <typename MapType>
    void removeOrderFromMap(MapType &map, const OrderLocator &locator);

    template <typename MapType>
    void modifyOrderInMap(MapType &map, const OrderLocator &locator, int newAmount);

    template <typename MapType>
    double getPriceFromMap(const MapType &map, int depth) const;

    template <typename MapType>
    int getVolumeFromMap(const MapType &map, int depth) const;

    template <typename MapType>
    void extractOrders(const MapType &map, std::vector<Order> &out) const;
};

#endif