#include "OrderBook/SymbolOrderBook.hpp"

void SymbolOrderBook::add(const Order &entry)
{
    std::unique_lock<std::mutex> lock(bookLock);

    // Ensure this order ID isn't already in the registry
    if (registry.count(entry.ticket))
    {
        // Or handle as an error, e.g., throw std::runtime_error("Duplicate order ID");
        return;
    }

    if (entry.side == 'B')
    {
        addOrderToMap(bids, entry);
    }
    else if (entry.side == 'A')
    {
        addOrderToMap(asks, entry);
    }
    else
    {
        // Invalid side
        return;
    }

    // Trigger callback
    if (onOrderAdded)
    {
        onOrderAdded(entry);
    }
}

void SymbolOrderBook::remove(int ticket)
{
    std::unique_lock<std::mutex> lock(bookLock);

    auto it = registry.find(ticket);
    if (it == registry.end())
    {
        // Order not found
        return;
    }

    const auto &locator = it->second;

    if (locator.side == 'B')
    {
        removeOrderFromMap(bids, locator);
    }
    else if (locator.side == 'A')
    {
        removeOrderFromMap(asks, locator);
    }

    registry.erase(it);

    // Trigger callback
    if (onOrderRemoved)
    {
        onOrderRemoved(ticket);
    }
}

void SymbolOrderBook::modify(int ticket, int newAmount)
{
    std::unique_lock<std::mutex> lock(bookLock);

    auto it = registry.find(ticket);
    if (it == registry.end())
    {
        // Order not found
        return;
    }

    // If new amount is zero or less, treat as a removal
    if (newAmount <= 0)
    {
        lock.unlock(); // Unlock before calling remove, which locks itself
        remove(ticket);
        return;
    }

    const auto &locator = it->second;
    int oldAmount = locator.position->quantity;

    if (locator.side == 'B')
    {
        modifyOrderInMap(bids, locator, newAmount);
    }
    else if (locator.side == 'A')
    {
        modifyOrderInMap(asks, locator, newAmount);
    }

    // Trigger callback
    if (onOrderModified)
    {
        onOrderModified(ticket, oldAmount, newAmount);
    }
}

double SymbolOrderBook::queryPrice(char side, int depth) const
{
    std::unique_lock<std::mutex> lock(bookLock);

    if (side == 'B')
    {
        return getPriceFromMap(bids, depth);
    }
    else if (side == 'A')
    {
        return getPriceFromMap(asks, depth);
    }
    return 0.0; // Invalid side
}

int SymbolOrderBook::queryVolume(char side, int depth) const
{
    std::unique_lock<std::mutex> lock(bookLock);

    if (side == 'B')
    {
        return getVolumeFromMap(bids, depth);
    }
    else if (side == 'A')
    {
        return getVolumeFromMap(asks, depth);
    }
    return 0; // Invalid side
}

std::vector<Order> SymbolOrderBook::getOrdersBySide(char side) const
{
    std::unique_lock<std::mutex> lock(bookLock);
    std::vector<Order> allEntries;

    if (side == 'B')
    {
        extractOrders(bids, allEntries);
    }
    else if (side == 'A')
    {
        extractOrders(asks, allEntries);
    }
    return allEntries;
}

// Private Helper Implementations
template <typename MapType>
void SymbolOrderBook::addOrderToMap(MapType &map, const Order &entry)
{
    PriceLevel &level = map[entry.price];

    level.entries.push_back(entry);
    level.totalAmount += entry.quantity;

    auto list_it = std::prev(level.entries.end());
    registry[entry.ticket] = {list_it, entry.price, entry.side};
}

template <typename MapType>
void SymbolOrderBook::removeOrderFromMap(MapType &map, const OrderLocator &locator)
{
    auto map_it = map.find(locator.price);
    if (map_it == map.end())
        return;
    PriceLevel &level = map_it->second;

    level.totalAmount -= locator.position->quantity;
    level.entries.erase(locator.position);

    if (level.entries.empty())
    {
        map.erase(map_it);
    }
}

template <typename MapType>
void SymbolOrderBook::modifyOrderInMap(MapType &map, const OrderLocator &locator, int newAmount)
{
    auto map_it = map.find(locator.price);
    if (map_it == map.end())
        return;

    PriceLevel &level = map_it->second;

    level.totalAmount -= locator.position->quantity;
    level.totalAmount += newAmount;

    locator.position->quantity = newAmount;
}

template <typename MapType>
double SymbolOrderBook::getPriceFromMap(const MapType &map, int depth) const
{
    if (depth < 0 || depth >= map.size())
    {
        return 0.0;
    }

    auto it = map.begin();
    std::advance(it, depth);
    return it->first;
}

template <typename MapType>
int SymbolOrderBook::getVolumeFromMap(const MapType &map, int depth) const
{
    if (depth < 0 || depth >= map.size())
    {
        return 0;
    }

    auto it = map.begin();
    std::advance(it, depth);       // Move iterator to the 'depth' level
    return it->second.totalAmount; // The value is the PriceLevel
}

template <typename MapType>
void SymbolOrderBook::extractOrders(const MapType &map, std::vector<Order> &out) const
{
    // Iterate through the map (sorted by price)
    for (const auto &pair : map)
    {
        const PriceLevel &level = pair.second;
        for (const Order &entry : level.entries)
        {
            out.push_back(entry);
        }
    }
}