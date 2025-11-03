#include "OrderBook.h"
#include <map>
#include <limits>
#include <algorithm>

OrderBook::OrderBook(const std::string &filename)
{
    orders = CSVReader::readCSV(filename);
    OrderBook::getKnownProducts();
}

OrderBook::~OrderBook() {}

void OrderBook::addOrder(const OrderBookEntry &order)
{

    orders.push_back(order);

    std::sort(orders.begin(), orders.end(), [](const OrderBookEntry &a, const OrderBookEntry &b)
              { return a.timestamp < b.timestamp; });
}

std::vector<std::string> OrderBook::getKnownProducts()
{
    std::map<std::string, bool> prodMap;

    std::vector<std::string> knownProducts;

    for (const OrderBookEntry &e : orders)
    {
        prodMap[e.product] = true;
    }

    for (auto const &pair : prodMap)
    {
        knownProducts.push_back(pair.first);
    }

    return knownProducts;
}

std::vector<OrderBookEntry> OrderBook::getOrders(OrderType type, const std::string &product, const std::string &timestamp) const
{
    std::vector<OrderBookEntry> result;
    for (const auto &order : orders)
    {
        if (order.orderType == type && order.product == product && order.timestamp == timestamp)
        {
            result.push_back(order);
        }
    }
    return result;
}

double OrderBook::getHighPrice(const std::vector<OrderBookEntry> &orders)
{
    double highPrice = 0.0;
    for (const auto &order : orders)
    {
        if (order.price > highPrice)
        {
            highPrice = order.price;
        }
    }
    return highPrice;
}

double OrderBook::getLowPrice(const std::vector<OrderBookEntry> &orders)
{
    double lowPrice = std::numeric_limits<double>::max();
    for (const auto &order : orders)
    {
        if (order.price < lowPrice)
        {
            lowPrice = order.price;
        }
    }
    return lowPrice;
}

std::string OrderBook::getEarliestTime()
{
    return orders[0].timestamp;
}

std::string OrderBook::getNextTime(const std::string &timestamp)
{

    for (const auto &order : orders)
    {
        if (order.timestamp > timestamp)
        {
            return order.timestamp.empty() ? orders[0].timestamp : order.timestamp;
        }
    }
    return "";
}

std::string OrderBook::getPrevTime(const std::string &timestamp)
{
    std::string prevTime = "";
    for (const auto &order : orders)
    {
        if (order.timestamp < timestamp)
        {
            prevTime = order.timestamp;
        }
        else
        {
            break;
        }
    }
    return prevTime;
}

double OrderBook::getMeanPrice(const std::vector<OrderBookEntry> &orders) const
{
    if (orders.empty())
    {
        return 0.0;
    }

    double totalPrice = 0.0;
    for (const auto &order : orders)
    {
        totalPrice += order.price;
    }
    return totalPrice / orders.size();
}

double OrderBook::getChangeInPrice(const std::string &timeStamp)
{
    std::string previousTime = getPrevTime(timeStamp);
    std::vector<OrderBookEntry> filteredOrders;
    for (const auto &order : orders)
    {
        if (order.timestamp == timeStamp || order.timestamp == previousTime)
        {
            filteredOrders.push_back(order);
        }
    }

    if (filteredOrders.size() < 2)
    {
        return 0.0;
    }

    double firstPrice = filteredOrders.front().price;
    double lastPrice = filteredOrders.back().price;
    return lastPrice - firstPrice;
}

std::vector<OrderBookEntry> OrderBook::matchOrders(const std::string &product, const std::string &currentTime)
{
    std::vector<OrderBookEntry> bidOrders = getOrders(OrderType::BID, product, currentTime);
    std::vector<OrderBookEntry> askOrders = getOrders(OrderType::ASK, product, currentTime);

    std::vector<OrderBookEntry> sales;

    OrderBookEntry sale;

    std::sort(bidOrders.begin(), bidOrders.end(), OrderBookEntry::compareByPriceDesc);

    std::sort(askOrders.begin(), askOrders.end(), OrderBookEntry::compareByPriceAsc);

    for (auto &ask : askOrders)
    {
        for (auto &bid : bidOrders)
        {
            if (bid.price >= ask.price)
            {

                OrderType type = OrderType::UNKNOWN;

                if (bid.username == "simuser")
                {
                    sale.username = "simuser";
                    sale.orderType = OrderType::BIDSALE;
                }
                else if (ask.username == "simuser")
                {
                    sale.username = "simuser";
                    sale.orderType = OrderType::ASKSALE;
                }

                sale = OrderBookEntry{ask.price, 0.0, currentTime, product, type};

                if (bid.amount == ask.amount)
                {

                    sale.amount = ask.amount;
                    sales.push_back(sale);
                    bid.amount = 0;

                    break;
                }
                else if (bid.amount > ask.amount)
                {
                    sale.amount = ask.amount;
                    sales.push_back(sale);
                    bid.amount -= ask.amount;
                    break;
                }
                else
                {

                    sale.amount = bid.amount;
                    ask.amount -= bid.amount;
                    sales.push_back(sale);
                    bid.amount = 0;
                    continue;
                }
            }
        }
    }

    return sales;
}