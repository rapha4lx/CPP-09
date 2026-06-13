#include "BitcoinExchange.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

static bool parseDate(const std::string& dateStr, int& year, int& month, int& day) {
    std::stringstream ss(dateStr);
    char sep1, sep2;
    ss >> year >> sep1 >> month >> sep2 >> day;
    return ss && sep1 == '-' && sep2 == '-' && ss.eof();
}

static void printResult(const std::string& dateStr, double value, double result) {
    std::cout << dateStr << " => " << value << " = " << std::fixed << std::setprecision(2) << result << std::endl;
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Error: could not open file." << std::endl;
        return 1;
    }

    BitcoinExchange btc;
    try {
        btc.loadDatabase("data.csv");
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    std::ifstream input(argv[1]);
    if (!input.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return 1;
    }

    std::string line;
    std::getline(input, line);

    while (std::getline(input, line)) {
        if (line.empty())
            continue;

        std::stringstream ss(line);
        std::string dateStr, valueStr;

        if (!std::getline(ss, dateStr, '|') || !std::getline(ss, valueStr)) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        while (!dateStr.empty() && std::isspace(dateStr[dateStr.size() - 1]))
            dateStr.erase(dateStr.size() - 1);
        while (!dateStr.empty() && std::isspace(dateStr[0]))
            dateStr.erase(0, 1);
        while (!valueStr.empty() && std::isspace(valueStr[valueStr.size() - 1]))
            valueStr.erase(valueStr.size() - 1);
        while (!valueStr.empty() && std::isspace(valueStr[0]))
            valueStr.erase(0, 1);

        int year, month, day;
        if (!parseDate(dateStr, year, month, day)) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        double value;
        std::stringstream valueStream(valueStr);
        if (!(valueStream >> value) || !valueStream.eof()) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        try {
            Date date(year, month, day);
            double result = btc.calculateValue(date, value);
            printResult(dateStr, value, result);
        } catch (const std::invalid_argument& e) {
            std::string err = e.what();
            if (err == "Invalid date")
                std::cerr << "Error: bad input => " << line << std::endl;
            else
                std::cerr << err << std::endl;
        } catch (const std::runtime_error& e) {
            std::cerr << e.what() << std::endl;
        }
    }

    return 0;
}