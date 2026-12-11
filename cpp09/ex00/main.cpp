#include "BitcoinExchange.hpp"

int main (int ac, char **av) {
    if (ac != 2) {
        std::cerr << "Error wrong number of argument" << std::endl;
        return 1;
    }
    BitcoinExchange exchange;
    try {
        exchange.loadDatabase("data.csv");
        exchange.processInputFile(av[1]);
    } catch (const std::exception &e) {
        std::cout << "Error " << e.what() << std::endl;
        return 1;
    }
    return 0;
}