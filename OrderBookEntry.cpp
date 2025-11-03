#include "OrderBookEntry.h"
#include <stdexcept>

// Additional member functions or implementations can be added here if needed.

OrderBookEntry::OrderBookEntry(double _price, double _amount, const std::string &_timestamp, const std::string &_product, OrderType _orderType, const std::string &_username)
    : price(_price), amount(_amount), timestamp(_timestamp), product(_product), orderType(_orderType), username(_username) {}

std::string OrderBookEntry::toString() const
{
    std::string orderTypeStr = (orderType == OrderType::BID ? "bid" : "ask");
    return orderTypeStr + " " + std::to_string(amount) + " " + product + " at " + std::to_string(price) + " on " + timestamp + " by " + username;
}

OrderType OrderBookEntry::stringToOrderType(const std::string &typeStr)
{
    if (typeStr == "bid")
    {
        return OrderType::BID;
    }
    else if (typeStr == "ask")
    {
        return OrderType::ASK;
    }
    else
    {
        throw std::invalid_argument("Invalid order type string: " + typeStr);
    }
}

bool OrderBookEntry::compareByPriceAsc(const OrderBookEntry &a, const OrderBookEntry &b)
{
    return a.price < b.price;
}

bool OrderBookEntry::compareByPriceDesc(const OrderBookEntry &a, const OrderBookEntry &b)
{
    return a.price > b.price;
}
