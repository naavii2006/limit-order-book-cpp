# Concurrent Order Matching Engine

A high-performance, thread-safe Limit Order Book (LOB) matching engine implemented in C++. 
This engine follows price-time priority to match Buy and Sell orders in real-time.

## Features
- **Price-Time Priority:** Uses `std::map` for price levels and `std::deque` for time priority.
- **Thread Safety:** Uses `std::mutex` and `std::lock_guard` for concurrent order processing.
- **Data-Driven:** Supports batch processing via an external test file.

## Build and Run
Ensure you have `g++` installed.

1. Compile:
   ```bash
   g++ -std=c++17 -pthread main.cpp -o matching_engine