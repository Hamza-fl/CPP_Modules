#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : vec(other.vec), deq(other.deq) {}

PmergeMe& PmergeMe::operator=(const PmergeMe &other) {
    if (this != &other) {
        vec = other.vec;
        deq = other.deq;
    }
    return *this;
}

PmergeMe::~PmergeMe() {}

void PmergeMe::parseInput(int ac, char **av) {
    for (int i = 1; i < ac; i++) {
        std::string token(av[i]);
        if (token.empty())
            throw std::runtime_error("empty argument ");
        for (std::size_t j = 0; j < token.size(); j++) {
            if (token[j] < '0' || token[j] > '9')
                throw std::runtime_error("invalid input: " + token);
        }
        double val = std::strtod(token.c_str(), NULL);
        if (errno == ERANGE || val < 0 || val > 2147483647.0)
            throw std::runtime_error("out of range: " + token);
        vec.push_back(static_cast<int>(val));
        deq.push_back(static_cast<int>(val));
    }
    if (vec.empty())
        throw std::runtime_error("no input provided");
}

void PmergeMe::printSequence(const std::string &str, const std::vector<int> &seq) {
    std::cout << str;
    for (std::size_t i = 0; i < seq.size(); i++)
        std::cout << " " << seq[i];
    std::cout << std::endl;
}

void PmergeMe::insertWithBinarySearchVec(std::vector<int> &chain,
	int value, std::size_t bound)
{
	std::size_t lo = 0;
	std::size_t hi = bound;

	while (lo < hi)
	{
		std::size_t mid = lo + (hi - lo) / 2;
		if (chain[mid] < value)
			lo = mid + 1;
		else
			hi = mid;
	}
	chain.insert(chain.begin() + lo, value);
}

std::vector<std::size_t> PmergeMe::buildJacobsthalGroups(std::size_t n) {
    std::vector<std::size_t> order;
    std::size_t prevJacob = 1;
    std::size_t currJacob = 3;
    std::size_t prev = 0;

    while (true) {
        std::size_t end = (currJacob > n) ? n : currJacob;
        for (std::size_t i = end; i > prev; i--)
            order.push_back(i - 1);
        if (currJacob >= n)
            break;
        prev = currJacob;

        std::size_t next = currJacob + 2 * prevJacob;
        prevJacob = currJacob;
        currJacob = next;
    }
    return order;
}

void PmergeMe::mergeInsertVector(std::vector<int> &seq) {
    std::size_t n = seq.size();

    if (n <= 1)
        return ;
    bool hasStraggler = (n % 2 != 0);

    std::vector<std::pair<int, int> > pairs;
    for(std::size_t i = 0; i + 1 < n; i += 2) {
        int x = seq[i];
        int y = seq[i + 1];
        if (x > y)
            std::swap(x, y);
        pairs.push_back(std::make_pair(x, y));
    }

    std::vector<int> bSeq;
    for(std::size_t i = 0; i < pairs.size(); ++i)
        bSeq.push_back(pairs[i].second);

    mergeInsertVector(bSeq);

    std::vector<std::size_t> pairIdx;
    for (std::size_t i = 0; i < pairs.size(); ++i)
		pairIdx.push_back(i);

    for (std::size_t i = 0; i < pairIdx.size(); ++i)
        for (std::size_t j = i + 1; j < pairIdx.size(); ++j)
            if(pairs[pairIdx[j]].second < pairs[pairIdx[i]].second)
                std::swap(pairIdx[i], pairIdx[j]);

    std::vector<std::pair<int, int> > sortedPairs;
	for (std::size_t i = 0; i < pairIdx.size(); ++i)
		sortedPairs.push_back(pairs[pairIdx[i]]);

    std::vector<int> mainChain;
    mainChain.push_back(sortedPairs[0].first);
    for (std::size_t i = 0; i < sortedPairs.size(); ++i)
        mainChain.push_back(bSeq[i]);

    std::vector<int> aValues;
	for (std::size_t i = 1; i < sortedPairs.size(); ++i)
		aValues.push_back(sortedPairs[i].first);

    if (!aValues.empty()) {
        std::vector<std::size_t> order = buildJacobsthalGroups(aValues.size());
        for(std::size_t i = 0; i < order.size(); ++i) {
            std::size_t aIdx = order[i];
            int bPartner = sortedPairs[aIdx + 1].second;
            std::size_t bound = mainChain.size();
            for (std::size_t p = 0; p < mainChain.size(); ++p) {
                if (mainChain[p] == bPartner) {
                    bound = p;
                    break;
                }
            }
            insertWithBinarySearchVec(mainChain, aValues[aIdx], bound);
        }
    }
    if (hasStraggler)
	{
		int straggler = seq[n - 1];
		insertWithBinarySearchVec(mainChain, straggler, mainChain.size());
	}
	seq = mainChain;
}

void PmergeMe::sortVector() {
	mergeInsertVector(vec);
}

void PmergeMe::insertWithBinarySearchDeq(std::deque<int> &chain, int value, std::size_t bound) {
    std::size_t lo = 0;
    std::size_t hi = bound;

    while (lo < hi) {
        std::size_t mid = lo + (hi - lo) / 2;
        if (chain[mid] < value)
            lo = mid + 1;
        else
            hi = mid;
    }
    chain.insert(chain.begin() + lo, value);
}

void PmergeMe::mergeInsertDeque(std::deque<int> &seq) {
    std::size_t n = seq.size();
    if (n <= 1)
        return ;
    bool hasStraggler = (n % 2 != 0);

    std::deque<std::pair<int, int> > pairs;
    for (std::size_t i = 0; i + 1 < n; i += 2) {
        int x = seq[i];
        int y = seq[i + 1];
        if (x > y)
            std::swap(x, y);
        pairs.push_back(std::make_pair(x, y));
    }

    std::deque<int> bSeq;
    for (std::size_t i = 0; i < pairs.size(); ++i)
        bSeq.push_back(pairs[i].second);

    mergeInsertDeque(bSeq);

    std::deque<std::size_t> pairIdx;
    for (std::size_t i = 0; i < pairs.size(); ++i)
        pairIdx.push_back(i);

    for (std::size_t i = 0; i < pairIdx.size(); ++i)
        for (std::size_t j = i + 1; j < pairIdx.size(); ++j)
            if(pairs[pairIdx[j]].second < pairs[pairIdx[i]].second)
                std::swap(pairIdx[i], pairIdx[j]);

    std::deque<std::pair<int, int> > sortedPairs;
    for (std::size_t i = 0; i < pairIdx.size(); ++i)
        sortedPairs.push_back(pairs[pairIdx[i]]);

    std::deque<int> mainChain;
    mainChain.push_back(sortedPairs[0].first);
    for(std::size_t i = 0; i < sortedPairs.size(); ++i)
        mainChain.push_back(bSeq[i]);

    std::deque<int> aValues;
    for (std::size_t i = 1; i < sortedPairs.size(); ++i)
        aValues.push_back(sortedPairs[i].first);

    if (!aValues.empty()) {
        std::vector<std::size_t> order = buildJacobsthalGroups(aValues.size());
        for (std::size_t i = 0; i < order.size(); ++i) {
            std::size_t aIdx = order[i];
            int bPartner = sortedPairs[aIdx + 1].second;
            std::size_t bound = mainChain.size();
            for (std::size_t p = 0; p < mainChain.size(); ++p) {
                if (mainChain[p] == bPartner) {
                    bound = p;
                    break ;
                }
            }
            insertWithBinarySearchDeq(mainChain, aValues[aIdx], bound);
        }
    }
    if (hasStraggler) {
        int straggler = seq[n - 1];
        insertWithBinarySearchDeq(mainChain, straggler, mainChain.size());
    }
    seq.assign(mainChain.begin(), mainChain.end());
}

void PmergeMe::sortDeque() {
    mergeInsertDeque(deq);
}

void PmergeMe::run() {
    printSequence("Before ", vec);

    std::clock_t startVec = std::clock();
    sortVector();
    std::clock_t endVec = std::clock();

    std::clock_t startDeq = std::clock();
    sortDeque();
    std::clock_t endDeq = std::clock();

    printSequence("After: ", vec);

    double timeVec = static_cast<double>(endVec - startVec);
    double timeDeq = static_cast<double>(endDeq - startDeq);

    std::cout << "Time to process a range of " << vec.size()
        << " elements with std::vector : " << timeVec << " us" << std::endl;
    std::cout << "Time to process a range of " << deq.size()
        << " elements with std::deque : " << timeDeq << " us" << std::endl;
}

