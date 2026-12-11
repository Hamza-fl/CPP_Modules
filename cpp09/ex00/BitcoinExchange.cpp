#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
    : db(other.db) {}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange &other) {
    if (this != &other)
        db = other.db;
    return *this;
}

BitcoinExchange::~BitcoinExchange() {}


void BitcoinExchange::loadDatabase(const std::string &filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("could not open db file");
    std::string line;
    std::getline(file, line);

    while(std::getline(file, line)) {
        if (line.empty())
            continue;
        std::size_t comma = line.find(',');
        if (comma == std::string::npos)
            continue;
        std::string date = line.substr(0, comma);
        std::string ratestr = line.substr(comma + 1);
        float rate = std::strtod(ratestr.c_str(), NULL);
        db[date] = rate;
    }
}

bool BitcoinExchange::isLeapYear (int year) {
    if (year % 4 != 0)
        return false;
    if (year % 100 != 0)
        return true;
    return (year % 400 == 0);
}

bool BitcoinExchange::isValidDate(const std::string &date) {
    if (date.size() != 10)
        return false;
    if (date[4] != '-' || date[7] != '-')
        return false;
    for (std::size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7)
            continue;
        if (!std::isdigit(static_cast<unsigned char>(date[i])))
            return false;
    }
    int year = std::atoi(date.substr(0, 4).c_str());
    int month = std::atoi(date.substr(5, 2).c_str());
    int day = std::atoi(date.substr(8, 2).c_str());

    if (month < 1 || month > 12)
        return false;
    if (day < 1)
        return false;
    const int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int maxDay = daysInMonth[month - 1];
    if (month == 2 && isLeapYear(year))
        maxDay = 29;
    if (day > maxDay)
        return false;
    return true;
}

bool BitcoinExchange::getRate(const std::string &date, float &rate) const {
    if (db.empty())
        return false;
    std::map<std::string, float>::const_iterator it = db.lower_bound(date);
    if (it != db.end() && it->first == date) {
        rate = it->second;
        return true;
    }
    if (it == db.begin())
        return false;
    --it;
    rate = it->second;
    return true;
}

bool BitcoinExchange::isValidValue(const std::string &value, float &result) {
    if (value.empty())
        return false;
    std::size_t i = 0;
    if (value[i] == '+' || value[i] == '-')
        i++;

    bool Digits = false;
    bool Dot = false;
    for (; i < value.size(); i++) {
        if (std::isdigit(static_cast<unsigned char>(value[i])))
            Digits = true;
        else if (value[i] == '.' && !Dot)
            Dot = true;
        else
            return false;
    }
    if (!Digits)
        return false;
    result = static_cast<float>(std::strtod(value.c_str(), NULL));
    return true;
}

void BitcoinExchange::processLine(const std::string &line) const {
    std::size_t sep = line.find('|');
    if (sep == std::string::npos) {
        std::cout << "Error: bad input => " << line << std::endl;
        return;
    }
    std::string datePart = line.substr(0, sep);
    std::string valuePart = line.substr(sep + 1);
    std::size_t start = 0;
    while (start < datePart.size() && datePart[start] == ' ')
        ++start;
    datePart = datePart.substr(start);
    while (!datePart.empty() && datePart[datePart.size() - 1] == ' ')
        datePart.erase(datePart.size() - 1);
    std::size_t startValue = 0;
    while (startValue < valuePart.size() && valuePart[startValue] == ' ')
        ++startValue;
    valuePart = valuePart.substr(startValue);
    while (!valuePart.empty() && valuePart[valuePart.size() - 1] == ' ')
        valuePart.erase(valuePart.size() - 1);

    if (!isValidDate(datePart)) {
        std::cout << "Error: bad input => " << line << std::endl;
        return;
    }
    float value;
    if (!isValidValue(valuePart, value)) {
        std::cout << "Error: bad inputt => " << line << std::endl;
		return;
    }
    if (value < 0) {
        std::cout << "Error: not a positive number." << std::endl;
		return;
    }
    if (value > 1000) {
        std::cout << "Error: too large a number." << std::endl;
		return;
    }
    float rate;
    if(!getRate(datePart, rate)) {
        std::cout << "Error: bad input => " << line << std::endl;
		return;
    }
    std::cout << datePart << " => " << value << " = " << (value * rate) << std::endl;
}

void BitcoinExchange::processInputFile(const std::string &filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("could not open file");
    std::string line;
    bool firstLine = true;

    while (std::getline(file, line)) {
        if (line.empty())
            continue;

        if (firstLine) {
            firstLine = false;
            if (line == "date | value")
                continue;
        }

        processLine(line);
    }
}