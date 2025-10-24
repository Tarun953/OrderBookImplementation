cmake_minimum_required(VERSION 3.10)

project(OrderBookImplementation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

set(ORDERBOOK_LIB_SRCS
    src/OrderBook/OrderBookManager.cpp
    src/OrderBook/SymbolOrderBook.cpp
)

add_library(OrderBook STATIC ${ORDERBOOK_LIB_SRCS})

target_include_directories(OrderBook
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

set(MAIN_EXEC_SRCS
    main.cpp
)

add_executable(order_book_app ${MAIN_EXEC_SRCS})

target_include_directories(order_book_app
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)
target_link_libraries(order_book_app
    PRIVATE
        OrderBook
)