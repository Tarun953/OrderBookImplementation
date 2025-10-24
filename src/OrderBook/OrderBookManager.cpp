#include "OrderBook/OrderBookManager.hpp"

std::shared_ptr<SymbolOrderBook> OrderBookManager::getBook(const std::string &instrument)
{
    std::shared_ptr<SymbolOrderBook> book;

    {
        std::unique_lock<std::mutex> lock(marketLock);
        auto it = marketBooks.find(instrument);
        if (it != marketBooks.end())
        {
            return it->second;
        }
    }

    std::unique_lock<std::mutex> lock(marketLock);
    auto it = marketBooks.find(instrument);
    if (it == marketBooks.end())
    {
        book = std::make_shared<SymbolOrderBook>();
        marketBooks[instrument] = book;
    }
    else
    {
        book = it->second;
    }

    return book;
}

void OrderBookManager::addOrder(const Order &order)
{
    auto book = getBook(order.instrument);
    book->add(order);
}

void OrderBookManager::removeOrder(const std::string &instrument, int ticket)
{
    auto book = getBook(instrument);
    book->remove(ticket);
}

void OrderBookManager::modifyOrder(const std::string &instrument, int ticket, int newQuantity)
{
    auto book = getBook(instrument);
    book->modify(ticket, newQuantity);
}

double OrderBookManager::getPrice(const std::string &instrument, char side, int level) const
{
    std::unique_lock<std::mutex> lock(marketLock);
    auto it = marketBooks.find(instrument);
    if (it == marketBooks.end())
    {
        return 0.0;
    }

    auto book = it->second;
    lock.unlock();

    return book->queryPrice(side, level);
}

int OrderBookManager::getTotalQuantity(const std::string &instrument, char side, int level) const
{
    std::unique_lock<std::mutex> lock(marketLock);
    auto it = marketBooks.find(instrument);
    if (it == marketBooks.end())
    {
        return 0; // No such instrument
    }

    auto book = it->second;
    lock.unlock();

    return book->queryVolume(side, level);
}

std::vector<Order> OrderBookManager::getOrders(const std::string &instrument, char side) const
{
    std::unique_lock<std::mutex> lock(marketLock);
    auto it = marketBooks.find(instrument);
    if (it == marketBooks.end())
    {
        return {};
    }

    auto book = it->second;
    lock.unlock();

    return book->getOrdersBySide(side);
}