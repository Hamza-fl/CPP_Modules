#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cctype>


class BitcoinExchange {

    private :
        std::map<std::string, float> db;

        bool    getRate(const std::string &data, float &rate) const;
        void    processLine(const std::string &line) const;
        static bool isValidDate(const std::string &date);
		static bool isValidValue(const std::string &value, float &result);
		static bool isLeapYear(int year);

    public :
        BitcoinExchange();
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &other);
        ~BitcoinExchange();

        void loadDatabase(const std::string &filename);
		void processInputFile(const std::string &filename);
};


#endif