# Crypto Trading System

A C++ console-based cryptocurrency trading simulation system that allows users to place bids and asks, manage a wallet, and interact with an order book loaded from CSV data.

## Features

- **Order Book Management**: Load and process cryptocurrency trading data from CSV files
- **Wallet System**: Track and manage cryptocurrency balances
- **Trading Operations**: Place bids and asks for various cryptocurrency pairs
- **Market Statistics**: View current market status and pricing information
- **Time-based Simulation**: Step through different time frames in the trading data

## Project Structure

```
.
├── main.cpp              # Application entry point
├── MerkelMain.cpp/h      # Main application logic and menu system
├── OrderBook.cpp/h       # Order book management and matching
├── OrderBookEntry.cpp/h  # Individual order entry representation
├── CSVReader.cpp/h       # CSV file parsing utilities
├── Wallet.cpp/h          # Wallet and balance management
├── orderbook.csv         # Sample trading data
└── CMakeLists.txt        # CMake build configuration
```

## Requirements

- **CMake** 3.10 or higher
- **C++ Compiler** with C++17 support (g++, clang++, etc.)
- **Linux/Unix environment** (or Windows with appropriate tooling)

## Building the Project

### Using CMake (Recommended)

1. Create a build directory:
```bash
mkdir build
cd build
```

2. Generate build files:
```bash
cmake ..
```

3. Build the project:
```bash
cmake --build .
```

4. The executable will be created at `build/bin/crypto_trading_system`

### Alternative: Direct Compilation

If you prefer to compile without CMake:
```bash
g++ -std=c++17 -Wall -Wextra -o crypto_trading_system \
    main.cpp MerkelMain.cpp OrderBook.cpp OrderBookEntry.cpp \
    CSVReader.cpp Wallet.cpp
```

## Running the Application

From the project root directory:
```bash
./build/bin/crypto_trading_system
```

Or if you compiled directly:
```bash
./crypto_trading_system
```

## Usage

The application presents an interactive menu with the following options:

1. **Help** - Display information about available commands
2. **View Status** - Show current market statistics and prices
3. **Make an Offer** - Place an ask order to sell cryptocurrency
4. **Make a Bid** - Place a bid order to buy cryptocurrency
5. **Show Wallet** - Display current wallet balances
6. **Next Time Frame** - Advance to the next time period in the simulation

### Example Workflow

1. Start the application
2. Check your wallet (Option 5) to see available balances
3. View market status (Option 2) to see current prices
4. Place bids or asks (Options 3-4) based on market conditions
5. Advance time (Option 6) to see how the market evolves

## Data Format

The system reads trading data from `orderbook.csv` with the following format:
```
timestamp,product,orderType,price,amount
```

Example:
```
2020/03/17 17:01:24.884492,ETH/BTC,bid,0.02187307,5.83
2020/03/17 17:01:24.884492,ETH/BTC,ask,0.02187308,10.25
```

## Contributing

Feel free to fork this project and submit pull requests with improvements or bug fixes.

## License

This project is available for educational and personal use.

## Author

DelcioKelson

---

**Note**: This is a simulation system for educational purposes and does not involve real cryptocurrency trading.
