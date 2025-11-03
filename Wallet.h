#include <map>
#pragma once
#include <string>
#include "OrderBookEntry.h"

class Wallet
{
public:

    Wallet();

    void updateBalance(const std::string &asset, double amount);
    bool hasSufficientFunds(const std::string &asset, double amount) const;

    std::string toString() const;

    bool canFulfillOrder(const OrderBookEntry &order) const;

private:
    std::map<std::string, double> holdings;
};
