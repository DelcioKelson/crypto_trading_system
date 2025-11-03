#pragma once
#include "OrderBookEntry.h"
#include "CSVReader.h"
#include <iostream>

class OrderBook
{
public:
    OrderBook(const std::string &filename);
    ~OrderBook();

    void addOrder(const OrderBookEntry &order);
    std::vector<std::string> getKnownProducts();
    std::vector<OrderBookEntry> getOrders(OrderType type, const std::string &product, const std::string &timestamp) const;

    static double getHighPrice(const std::vector<OrderBookEntry> &orders);
    static double getLowPrice(const std::vector<OrderBookEntry> &orders);
    double getMeanPrice(const std::vector<OrderBookEntry> &orders) const;
    double getChangeInPrice(const std::string &timeStamp);
    std::string getEarliestTime();

    std::string getNextTime(const std::string &timestamp);
    std::string getPrevTime(const std::string &timestamp);

    std::vector<OrderBookEntry> matchOrders(const std::string &product, const std::string &currentTime);
    std::vector<OrderBookEntry> getOrderBookEntries() const;
    

private:
    std::vector<OrderBookEntry> orders;
};
