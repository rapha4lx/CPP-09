#include "BitcoinExchange.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

Date::Date() : _year(0), _month(1), _day(1) {}

Date::Date(int year, int month, int day) : _year(year), _month(month), _day(day) {
    validate();
}

Date::Date(const Date& other) : _year(other._year), _month(other._month), _day(other._day) {}

Date& Date::operator=(const Date& other) {
    if (this != &other) {
        _year = other._year;
        _month = other._month;
        _day = other._day;
    }
    return *this;
}

Date::~Date() {}

int Date::getYear() const { return _year; }
int Date::getMonth() const { return _month; }
int Date::getDay() const { return _day; }

bool Date::isLeapYear(int year) const {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int Date::daysInMonth(int month, int year) const {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year))
        return 29;
    return days[month - 1];
}

void Date::validate() const {
    if (_year < 0 || _month < 1 || _month > 12 || _day < 1 || _day > daysInMonth(_month, _year))
        throw std::invalid_argument("Invalid date");
}

bool Date::operator<(const Date& other) const {
    if (_year != other._year) return _year < other._year;
    if (_month != other._month) return _month < other._month;
    return _day < other._day;
}

bool Date::operator>(const Date& other) const {
    return other < *this;
}

bool Date::operator==(const Date& other) const {
    return _year == other._year && _month == other._month && _day == other._day;
}

bool Date::operator<=(const Date& other) const {
    return *this < other || *this == other;
}

bool Date::operator>=(const Date& other) const {
    return *this > other || *this == other;
}

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) : _database(other._database) {}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
    if (this != &other) {
        _database = other._database;
    }
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}

void BitcoinExchange::loadDatabase(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("Error: could not open file.");

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string dateStr, valueStr;

        if (!std::getline(ss, dateStr, ',') || !std::getline(ss, valueStr))
            continue;

        int year, month, day;
        char sep1, sep2;
        std::stringstream dateStream(dateStr);
        dateStream >> year >> sep1 >> month >> sep2 >> day;

        if (sep1 != '-' || sep2 != '-')
            continue;

        double value;
        std::stringstream valueStream(valueStr);
        valueStream >> value;

        try {
            Date date(year, month, day);
            _database[date] = value;
        } catch (const std::exception&) {}
    }
}

double BitcoinExchange::getPriceForDate(const Date& date) const {
    if (_database.empty())
        throw std::runtime_error("Error: database is empty.");

    std::map<Date, double>::const_iterator it = _database.lower_bound(date);

    if (it != _database.end() && it->first == date)
        return it->second;

    if (it == _database.begin())
        throw std::runtime_error("Error: no earlier date found in database.");

    --it;
    return it->second;
}

void BitcoinExchange::validateValue(double value) const {
    if (value < 0)
        throw std::invalid_argument("Error: not a positive number.");
    if (value > 1000)
        throw std::invalid_argument("Error: too large a number.");
}

double BitcoinExchange::calculateValue(const Date& date, double value) const {
    validateValue(value);
    double price = getPriceForDate(date);
    return value * price;
}