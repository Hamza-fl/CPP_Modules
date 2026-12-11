#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <vector>
#include <deque>
#include <cstdlib>
#include <ctime>
#include <cerrno>

class PmergeMe {
    private :
        std::vector<int> vec;
        std::deque<int> deq;

        void    sortVector();
        void    mergeInsertVector(std::vector<int> &seq);
        void    insertWithBinarySearchVec(std::vector<int> &chain, int value, std::size_t bound);

        void	sortDeque();
		void	mergeInsertDeque(std::deque<int> &seq);
		void	insertWithBinarySearchDeq(std::deque<int> &chain,int value, std::size_t bound);

        static std::vector<std::size_t> buildJacobsthalGroups(std::size_t n);
        static void printSequence(const std::string &label, const std::vector<int> &seq);

        public :
            PmergeMe();
            PmergeMe(const PmergeMe &other);
            PmergeMe& operator=(const PmergeMe &other);
            ~PmergeMe();

            void    parseInput(int ac, char **av);
            void    run();
};


#endif