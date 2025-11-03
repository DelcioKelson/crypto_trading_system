#pragma once

#include "OrderBookEntry.h"
#include <vector>
#include <string>

class CSVReader
{
public:
    CSVReader();
    static std::vector<OrderBookEntry> readCSV(const std::string &filename);
    static std::vector<std::string> tokenise(const std::string &line, const std::string &delimiter);

private:
    static OrderBookEntry parseEntry(const std::vector<std::string> &tokens);
};