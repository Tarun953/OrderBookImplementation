#include "OrderBook/OrderBookManager.hpp"
#include <iostream>
#include <iomanip> // For std::setw, std::fixed, std::setprecision

// Helper to print a single query result
void queryAndPrint(OrderBookManager &manager, const std::string &instr, char side, int level)
{
    std::string sideName = (side == 'B') ? "BID" : "ASK";
    double price = manager.getPrice(instr, side, level);
    int quantity = manager.getTotalQuantity(instr, side, level);

    std::cout << "  Query: " << sideName << " @ Level " << level << " -> " << "Price: " << price << ", Aggregated Quantity: " << quantity << std::endl;
}

int main()
{
    OrderBookManager manager;

    // --- Setup Callbacks (Extensibility) ---
    auto book = manager.getBook("AAPL");

    // --- Add Orders ---
    std::cout << "\n>>> Adding initial orders...\n";
    long time = 1000;
    manager.addOrder({101, "AAPL", 'B', 150.10, 100, time++});
    manager.addOrder({102, "AAPL", 'B', 150.20, 50, time++});
    manager.addOrder({103, "AAPL", 'B', 150.10, 75, time++});

    manager.addOrder({201, "AAPL", 'A', 150.50, 200, time++});
    manager.addOrder({202, "AAPL", 'A', 150.60, 100, time++});
    manager.addOrder({203, "AAPL", 'A', 150.50, 50, time++});

    manager.addOrder({301, "MSFT", 'B', 300.00, 500, time++});
    manager.addOrder({302, "MSFT", 'A', 301.00, 300, time++});

    // --- Query Data ---
    std::cout << "\n>>> Querying book for AAPL...\n";
    queryAndPrint(manager, "AAPL", 'B', 0); // Best bid
    queryAndPrint(manager, "AAPL", 'B', 1); // Second best bid
    queryAndPrint(manager, "AAPL", 'A', 0); // Best ask
    queryAndPrint(manager, "AAPL", 'A', 1); // Second best ask

    // --- Modify an Order ---
    std::cout << "\n>>> Modifying order 102 (AAPL Bid 150.20) from 50 to 80...\n";
    manager.modifyOrder("AAPL", 102, 80);
    queryAndPrint(manager, "AAPL", 'B', 0); // Best bid is still 150.20

    // --- Remove an Order ---
    std::cout << "\n>>> Removing order 102...\n";
    manager.removeOrder("AAPL", 102);

    std::cout << "\n>>> After removal, new best bid should be 150.10...\n";
    queryAndPrint(manager, "AAPL", 'B', 0); // Best bid is now 150.10

    // --- Remove an order that empties a price level ---
    std::cout << "\n>>> Removing order 302 (MSFT Ask 301.00)...\n";
    manager.removeOrder("MSFT", 302);
    queryAndPrint(manager, "MSFT", 'A', 0); // Should now be 0.0 / 0

    return 0;
}
