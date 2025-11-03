#pragma once

#include <iostream>
#include <vector>
#include "OrderBook.h"
#include "Wallet.h"

class MerkelMain
{
public:
    MerkelMain();

    void init();

private:
    std::string currentTime;

    void displayMenu();

    void displayStats();

    void processUserOption(int option);

    void enterAsk();

    void enterBid();

    void printWallet();

    int getUserOption();

    void gotoNextTimeFrame();

    OrderBook orderBook{"orderbook.csv"};

    Wallet wallet;
};
