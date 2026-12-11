#include "PmergeMe.hpp"

int main (int ac, char **av) {
    if (ac < 2) {
        std::cerr << "Error" << std::endl;
        return 1;
    }
    PmergeMe pm;
    try {
        pm.parseInput(ac, av);
        pm.run();
    }catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}