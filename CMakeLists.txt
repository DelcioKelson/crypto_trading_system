cmake_minimum_required(VERSION 3.10)

# Project name
project(CryptoTradingSystem VERSION 1.0)

# Specify the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add compiler warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# Source files
set(SOURCES
    main.cpp
    MerkelMain.cpp
    OrderBook.cpp
    OrderBookEntry.cpp
    CSVReader.cpp
    Wallet.cpp
)

# Header files (for IDE support)
set(HEADERS
    MerkelMain.h
    OrderBook.h
    OrderBookEntry.h
    CSVReader.h
    Wallet.h
)

# Create executable
add_executable(crypto_trading_system ${SOURCES} ${HEADERS})

# Copy CSV file to build directory
configure_file(orderbook.csv orderbook.csv COPYONLY)

# Optional: Set output directory
set_target_properties(crypto_trading_system PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
