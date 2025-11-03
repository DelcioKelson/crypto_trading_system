#pragma once
#include <string>

enum class OrderType
{
    BID,
    ASK,
    UNKNOWN,
    BIDSALE,
    ASKSALE
};

class OrderBookEntry
{
public:
    double price;
    double amount;
    std::string timestamp;
    std::string product;
    OrderType orderType;
    std::string username;

    OrderBookEntry() = default;
    OrderBookEntry(double _price, double _amount, const std::string &_timestamp, const std::string &_product, OrderType _orderType, const std::string &_username = "dataset");

    std::string toString() const;

    static OrderType stringToOrderType(const std::string &typeStr);
    static bool compareByPriceAsc(const OrderBookEntry &a, const OrderBookEntry &b);
    static bool compareByPriceDesc(const OrderBookEntry &a, const OrderBookEntry &b);

}; // OrderBookEntry