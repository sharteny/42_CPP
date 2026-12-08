#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <stdexcept>

BitcoinExchange::BitcoinExchange() {}
BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _db(other._db) {}
BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other) {
    if (this != &other)
        _db = other._db;
    return *this;
}
BitcoinExchange::~BitcoinExchange() {}

std::string BitcoinExchange::trim(const std::string &s) {
    const char *ws = " \t\r\n";
    std::string::size_type b = s.find_first_not_of(ws);
    if (b == std::string::npos)
        return "";
    std::string::size_type e = s.find_last_not_of(ws);
    return s.substr(b, e - b + 1);
}

bool BitcoinExchange::isValidDate(const std::string &d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-')
        return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7)
            continue;
        if (d[i] < '0' || d[i] > '9')
            return false;
    }
    int y = std::atoi(d.substr(0, 4).c_str());
    int m = std::atoi(d.substr(5, 2).c_str());
    int day = std::atoi(d.substr(8, 2).c_str());
    if (m < 1 || m > 12 || day < 1)
        return false;
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    int maxDay = days[m - 1];
    if (m == 2 && leap)
        maxDay = 29;
    return day <= maxDay;
}

bool BitcoinExchange::parseValue(const std::string &s, double &out) {
    if (s.empty())
        return false;
    // допускаем только цифры, '.', и знак в начале (чтобы отсечь nan, inf, 0x..., 1e5)
    int dots = 0, digits = 0;
    for (std::string::size_type i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c >= '0' && c <= '9')
            digits++;
        else if (c == '.')
            dots++;
        else if ((c == '-' || c == '+') && i == 0)
            continue;
        else
            return false;
    }
    if (dots > 1 || digits == 0)
        return false;
    out = std::strtod(s.c_str(), NULL);
    return true;
}

void BitcoinExchange::loadDatabase(const std::string &filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("could not open database.");
    std::string line;
    std::getline(file, line); // заголовок
    while (std::getline(file, line)) {
        std::string::size_type pos = line.find(',');
        if (pos == std::string::npos)
            continue;
        std::string date = trim(line.substr(0, pos));
        std::string rateStr = trim(line.substr(pos + 1));
        double rate;
        if (!isValidDate(date) || !parseValue(rateStr, rate))
            continue;
        _db[date] = rate;
    }
    if (_db.empty())
        throw std::runtime_error("database is empty.");
}

bool BitcoinExchange::getRate(const std::string &date, double &rate) const {
    std::map<std::string, double>::const_iterator it = _db.lower_bound(date);
    if (it != _db.end() && it->first == date) {
        rate = it->second;
        return true;
    }
    if (it == _db.begin())
        return false; // все даты в базе позже нашей
    --it;
    rate = it->second;
    return true;
}

void BitcoinExchange::processInput(const std::string &filename) const {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }
    std::string line;
    std::getline(file, line); // заголовок "date | value"
    while (std::getline(file, line)) {
        std::string::size_type pos = line.find(" | ");
        if (pos == std::string::npos) {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }
        std::string date = trim(line.substr(0, pos));
        std::string valStr = trim(line.substr(pos + 3));
        double value;
        if (!isValidDate(date) || !parseValue(valStr, value)) {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }
        if (value < 0) {
            std::cout << "Error: not a positive number." << std::endl;
            continue;
        }
        if (value > 1000) {
            std::cout << "Error: too large a number." << std::endl;
            continue;
        }
        double rate;
        if (!getRate(date, rate)) {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }
        std::cout << date << " => " << valStr << " = " << value * rate << std::endl;
    }
}