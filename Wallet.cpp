#include "Wallet.h"
#include <iostream>
#include <sstream>
#include "CSVReader.h"

Wallet::Wallet() {}

void Wallet::updateBalance(const std::string &asset, double amount)
{

    if (amount == 0)
    {
        throw std::invalid_argument("Amount to update cannot be zero.");
    }

    if (holdings.find(asset) == holdings.end())
    {
        holdings[asset] = 0.0;
    }

    if (holdings[asset] + amount < 0)
    {
        throw std::runtime_error("Insufficient funds for asset: " + asset);
    }

    if (holdings[asset] + amount == 0)
    {
        holdings.erase(asset);
        return;
    }
    holdings[asset] += amount;
}

bool Wallet::hasSufficientFunds(const std::string &asset, double amount) const
{
    auto it = holdings.find(asset);
    return it != holdings.end() && it->second >= amount;
}

std::string Wallet::toString() const
{
    std::ostringstream oss;
    for (const auto &pair : holdings)
    {
        oss << "Asset: " << pair.first << ", Balance: " << pair.second << std::endl;
    }
    return oss.str();
}

bool Wallet::canFulfillOrder(const OrderBookEntry &order) const
{
    std::vector<std::string> currencies = CSVReader::tokenise(order.product, "/");

    double amount;
    if (order.orderType == OrderType::BID)
    {

        std::string baseCurrency = currencies[0];
        return hasSufficientFunds(baseCurrency, order.amount);
    }
    else
    {
        std::string quoteCurrency = currencies[1];
        amount = order.amount * order.price;
        return hasSufficientFunds(quoteCurrency, amount);
    }

    return false;
}