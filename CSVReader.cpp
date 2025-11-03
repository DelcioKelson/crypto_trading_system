#include "CSVReader.h"
#include <fstream>
#include <iostream>

CSVReader::CSVReader() {}

std::vector<OrderBookEntry> CSVReader::readCSV(const std::string &filename)
{
    std::ifstream fileStream{filename};
    std::string delimiter = ",";
    unsigned long lineCount = 0;
    std::vector<std::string> tokens;
    std::vector<OrderBookEntry> orders;

    if (!fileStream.is_open())
    {
        std::cerr << "Could not open the file: " << filename << std::endl;
        return orders;
    }

    std::string line;
    while (std::getline(fileStream, line))
    {
        lineCount++;
        tokens = tokenise(line, delimiter);
        if (tokens.size() != 5)
        {
            std::cerr << "Invalid number of tokens to construct OrderBookEntry, line: " << lineCount << std::endl;
        }
        else
        {
            orders.push_back(CSVReader::parseEntry(tokens));
        }
    }
    fileStream.close();
    return orders;
}

std::vector<std::string> CSVReader::tokenise(const std::string &line, const std::string &delimiter)
{
    // Implementation for tokenizing CSV file goes here.

    int start = line.find_first_not_of(delimiter, 0);

    int end = 0;

    std::vector<std::string> tokens;
    std::string token;

    do
    {
        end = line.find(delimiter, start);

        if (start == end || start == line.length())
        {
            break;
        }

        else if (end >= 0)
        {
            token = line.substr(start, end - start);
        }
        else
        {
            token = line.substr(start, line.length() - start);
        }

        tokens.push_back(token);
        start = line.find_first_not_of(delimiter, end);

    } while (end != std::string::npos);

    return tokens;
}

OrderBookEntry CSVReader::parseEntry(const std::vector<std::string> &tokens)
{
    std::string timestamp = tokens[0];
    std::string product = tokens[1];
    OrderType orderType = OrderBookEntry::stringToOrderType(tokens[2]);
    double price = 0.0;
    double amount = 0.0;
    try
    {

        price = std::stod(tokens[3]);
        amount = std::stod(tokens[4]);
    }
    catch (const std::exception &e)
    {
        throw std::invalid_argument("Invalid token format for price or amount");
    }

    return OrderBookEntry(price, amount, timestamp, product, orderType);
}