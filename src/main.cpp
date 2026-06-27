#include <iostream>
#include <map>
#include <deque>
#include <mutex>
#include <thread>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <vector>


using namespace std;

enum Side { BUY, SELL };

struct Order {
    int id;
    Side side;
    double price;
    int quantity;
};

class OrderBook {
private:

    map<double, deque<Order>, greater<double>> bids;
    map<double, deque<Order>> asks;
    mutex mtx;

public:
    void processOrder(Order order) {
        lock_guard<mutex> lock(mtx);

        if (order.side == BUY) {
            matchBuyOrder(order);
        } else {
            matchSellOrder(order);
        }
    }

private:
    void matchBuyOrder(Order& order) {
        auto it = asks.begin();
        while (it != asks.end() && order.quantity > 0 && order.price >= it->first) {
            auto& ordersAtPrice = it->second;

            while (!ordersAtPrice.empty() && order.quantity > 0) {
                Order& bestAsk = ordersAtPrice.front();
                int matchedQty = min(order.quantity, bestAsk.quantity);
                
                cout << "TRADE: " << matchedQty << " shares at $" << bestAsk.price << endl;
                
                order.quantity -= matchedQty;
                bestAsk.quantity -= matchedQty;

                if (bestAsk.quantity == 0) ordersAtPrice.pop_front();
            }

            if (ordersAtPrice.empty()) it = asks.erase(it);
            else break;
        }

        if (order.quantity > 0) bids[order.price].push_back(order);
    }

    void matchSellOrder(Order& order) {
        auto it = bids.begin();
        while (it != bids.end() && order.quantity > 0 && order.price <= it->first) {
            auto& ordersAtPrice = it->second;

            while (!ordersAtPrice.empty() && order.quantity > 0) {
                Order& bestBid = ordersAtPrice.front();
                int matchedQty = min(order.quantity, bestBid.quantity);
                
                cout << "TRADE: " << matchedQty << " shares at $" << bestBid.price << endl;
                
                order.quantity -= matchedQty;
                bestBid.quantity -= matchedQty;

                if (bestBid.quantity == 0) ordersAtPrice.pop_front();
            }

            if (ordersAtPrice.empty()) it = bids.erase(it);
            else break;
        }

        if (order.quantity > 0) asks[order.price].push_back(order);
    }
};

void runTestHarness(OrderBook& ob, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open test file!" << endl;
        return;
    }

    string line;
    int id = 1;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        stringstream ss(line);
        string sideStr;
        double price;
        int qty;
        char comma1, comma2;

        getline(ss, sideStr, ','); 
        ss >> price >> comma1 >> qty;

        Side side = (sideStr == "B") ? BUY : SELL;
        
        cout << "Injecting: " << (side == BUY ? "BUY" : "SELL") 
             << " | Price: " << price << " | Qty: " << qty << endl;
             
        ob.processOrder({id++, side, price, qty});
    }
}

int main() {
    OrderBook ob;
    runTestHarness(ob, "test.txt");
    return 0;
}