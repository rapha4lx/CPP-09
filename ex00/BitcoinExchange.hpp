#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

class Date {
private:
    int _year;
    int _month;
    int _day;

    bool isLeapYear(int year) const;
    int daysInMonth(int month, int year) const;
    void validate() const;

public:
    Date();
    Date(int year, int month, int day);
    Date(const Date& other);
    Date& operator=(const Date& other);
    ~Date();

    int getYear() const;
    int getMonth() const;
    int getDay() const;

    bool operator<(const Date& other) const;
    bool operator>(const Date& other) const;
    bool operator==(const Date& other) const;
    bool operator<=(const Date& other) const;
    bool operator>=(const Date& other) const;
};

class BitcoinExchange {
private:
    std::map<Date, double> _database;

    void validateValue(double value) const;

public:
    BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& other);
    BitcoinExchange& operator=(const BitcoinExchange& other);
    ~BitcoinExchange();

    void loadDatabase(const std::string& filename);
    double getPriceForDate(const Date& date) const;
    double calculateValue(const Date& date, double value) const;
};

#endif