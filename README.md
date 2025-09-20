# Binance++

A cryptocurrency trading simulator built in C++ that mimics the functionality of a cryptocurrency exchange. This project implements an order book system with bid/ask functionality, wallet management, and market statistics analysis using real market data.

## Features

- **Interactive Trading Interface**: Console-based menu system for trading operations
- **Order Book Management**: Complete bid/ask order processing and matching
- **Wallet System**: Multi-currency wallet with balance tracking and transaction validation
- **Market Statistics**: Real-time market data analysis and statistics
- **CSV Data Processing**: Reads and processes real cryptocurrency market data
- **Time-based Simulation**: Step-through market data chronologically

## Project Structure

```
├── src/                  # Source code directory
│   ├── main.cpp          # Entry point of the application
│   ├── BinanceMain.h/cpp # Main application controller
│   ├── OrderBook.h/cpp   # Order book implementation
│   ├── OrderBookEntry.h/cpp # Individual order entry class
│   ├── Wallet.h/cpp      # Wallet management system
│   └── CSVReader.h/cpp   # CSV file parsing utilities
├── 20200317.csv          # Sample market data (ETH/BTC trading data)
├── README.md             # Project documentation
├── .gitignore            # Git ignore file
└── main                  # Compiled executable (gitignored)
```

## Classes Overview

### BinanceMain

The main application controller that handles:

- User interface and menu system
- User input processing
- Application flow control
- Integration between all components

### OrderBook

Manages the trading order book:

- Loads market data from CSV files
- Processes bid and ask orders
- Calculates market statistics
- Handles order matching and execution

### OrderBookEntry

Represents individual trading orders with:

- Timestamp
- Product pair (e.g., ETH/BTC)
- Order type (BID, ASK, BID_SALE, ASK_SALE)
- Price and amount
- Username/trader identification

### Wallet

Manages user's cryptocurrency holdings:

- Multi-currency support
- Balance tracking
- Transaction validation
- Currency insertion and withdrawal

### CSVReader

Utility class for parsing market data:

- CSV file reading and tokenization
- String to OrderBookEntry conversion
- Data validation and error handling

## Getting Started

### Prerequisites

- C++ compiler with C++11 support (g++, clang++, or MSVC)
- Make (optional, for build automation)

### Building the Project

#### Option 1: Direct compilation

```bash
g++ -std=c++11 src/*.cpp -o main
```

#### Option 2: Individual file compilation

```bash
cd src
g++ -std=c++11 -c main.cpp
g++ -std=c++11 -c BinanceMain.cpp
g++ -std=c++11 -c OrderBook.cpp
g++ -std=c++11 -c OrderBookEntry.cpp
g++ -std=c++11 -c Wallet.cpp
g++ -std=c++11 -c CSVReader.cpp
g++ -std=c++11 *.o -o ../main
cd ..
```

#### Option 3: Build from project root

```bash
g++ -std=c++11 -I src src/*.cpp -o main
```

### Running the Application

```bash
./main
```

## Usage

Once the application starts, you'll see the Binance++ menu:

```
 BINANCE++
--------------

1: Print help
2: Print exchange stats
3: Make an Ask
4: Make a bid
5: Print wallet
6: Continue

============
Current Time is: [timestamp]

Type in 1-6
```

### Menu Options

1. **Print help**: Display available commands and usage instructions
2. **Print exchange stats**: Show current market statistics and data
3. **Make an Ask**: Create a sell order (format: `product,price,amount`)
4. **Make a bid**: Create a buy order (format: `product,price,amount`)
5. **Print wallet**: Display current wallet balances
6. **Continue**: Advance to the next time frame in the simulation

### Order Entry Format

When making bids or asks, use the following format:

```
ETH/BTC,0.02187,10.5
```

- **Product**: Currency pair (e.g., ETH/BTC, BTC/USD)
- **Price**: Price per unit
- **Amount**: Quantity to trade

## Sample Data

The project includes sample market data (`20200317.csv`) containing real ETH/BTC trading data from March 17, 2020. The CSV format includes:

- Timestamp
- Currency pair
- Order type (bid/ask)
- Price
- Amount

---

This was a course project for [Object Oriented Programming Specialization](https://www.coursera.org/programs/cs-spring-2025-cohort-ro5z8/specializations/object-oriented-programming-s12n?collectionId=GghQl)
By [Dr Matthew Yee-King](https://www.coursera.org/instructor/matthew-yee-king)
