#ifndef PRICE_LEVEL_HPP
#define PRICE_LEVEL_HPP

#include "Order.hpp"
#include <list>

class PriceLevel
{
public:
    std::list<Order> entries;
    int totalAmount{0};
};

#endif
