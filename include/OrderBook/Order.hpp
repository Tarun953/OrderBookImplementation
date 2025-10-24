#ifndef ORDER_HPP
#define ORDER_HPP

#include <string>

struct Order
{
    int ticket;
    std::string instrument;
    char side;
    double price;
    int quantity;
    long entryTime;
};
#endif