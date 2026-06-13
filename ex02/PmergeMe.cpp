#include "PmergeMe.hpp"

PmergeMe::PmergeMe() : _vectorTime(0), _dequeTime(0) {}

PmergeMe::PmergeMe(const PmergeMe& other)
    : _vector(other._vector), _deque(other._deque),
      _vectorTime(other._vectorTime), _dequeTime(other._dequeTime) {}

PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
    if (this != &other) {
        _vector = other._vector;
        _deque = other._deque;
        _vectorTime = other._vectorTime;
        _dequeTime = other._dequeTime;
    }
    return *this;
}

PmergeMe::~PmergeMe() {}

void PmergeMe::parseInput(char** argv, std::vector<int>& container) {
    for (int i = 1; argv[i]; ++i) {
        char* endptr;
        long value = std::strtol(argv[i], &endptr, 10);
        if (*endptr != '\0' || value <= 0 || value > std::numeric_limits<int>::max()) {
            throw std::invalid_argument("Error: invalid input");
        }
        container.push_back(static_cast<int>(value));
    }
    if (container.empty()) {
        throw std::invalid_argument("Error: no input provided");
    }
    validateInput(container);
}

void PmergeMe::parseInput(char** argv, std::deque<int>& container) {
    for (int i = 1; argv[i]; ++i) {
        char* endptr;
        long value = std::strtol(argv[i], &endptr, 10);
        if (*endptr != '\0' || value <= 0 || value > std::numeric_limits<int>::max()) {
            throw std::invalid_argument("Error: invalid input");
        }
        container.push_back(static_cast<int>(value));
    }
    if (container.empty()) {
        throw std::invalid_argument("Error: no input provided");
    }
    validateInput(container);
}

void PmergeMe::validateInput(const std::vector<int>& container) const {
    for (size_t i = 0; i < container.size(); ++i) {
        if (container[i] <= 0) {
            throw std::invalid_argument("Error: non-positive integer found");
        }
    }
}

void PmergeMe::validateInput(const std::deque<int>& container) const {
    for (size_t i = 0; i < container.size(); ++i) {
        if (container[i] <= 0) {
            throw std::invalid_argument("Error: non-positive integer found");
        }
    }
}

void PmergeMe::printBefore(const std::vector<int>& container) const {
    std::cout << "Before: ";
    for (size_t i = 0; i < container.size(); ++i) {
        std::cout << container[i];
        if (i != container.size() - 1) std::cout << " ";
    }
    std::cout << std::endl;
}

void PmergeMe::printAfter(const std::vector<int>& container) const {
    std::cout << "After: ";
    for (size_t i = 0; i < container.size(); ++i) {
        std::cout << container[i];
        if (i != container.size() - 1) std::cout << " ";
    }
    std::cout << std::endl;
}

void PmergeMe::printTiming() const {
    std::cout << "Time to process a range of " << _vector.size()
              << " elements with std::vector : " << _vectorTime << " us" << std::endl;
    std::cout << "Time to process a range of " << _deque.size()
              << " elements with std::deque  : " << _dequeTime << " us" << std::endl;
}

std::vector<int> PmergeMe::generateJacobsthal(size_t n) const {
    std::vector<int> jacobsthal;
    if (n == 0) return jacobsthal;
    jacobsthal.push_back(0);
    if (n == 1) return jacobsthal;
    jacobsthal.push_back(1);
    for (size_t i = 2; i < n; ++i) {
        int next = jacobsthal[i - 1] + 2 * jacobsthal[i - 2];
        jacobsthal.push_back(next);
    }
    return jacobsthal;
}

void PmergeMe::insertWithJacobsthalVector(std::vector<int>& mainChain, const std::vector<int>& pend) {
    std::vector<int> jacobsthal = generateJacobsthal(pend.size());
    std::vector<bool> inserted(pend.size(), false);

    for (size_t i = 0; i < jacobsthal.size(); ++i) {
        int idx = jacobsthal[i];
        if (static_cast<size_t>(idx) < pend.size() && !inserted[idx]) {
            std::vector<int>::iterator insertIt = std::lower_bound(mainChain.begin(), mainChain.end(), pend[idx]);
            mainChain.insert(insertIt, pend[idx]);
            inserted[idx] = true;
        }
    }

    for (size_t i = 0; i < pend.size(); ++i) {
        if (!inserted[i]) {
            std::vector<int>::iterator insertIt = std::lower_bound(mainChain.begin(), mainChain.end(), pend[i]);
            mainChain.insert(insertIt, pend[i]);
        }
    }
}

void PmergeMe::insertWithJacobsthalDeque(std::deque<int>& mainChain, const std::deque<int>& pend) {
    std::vector<int> jacobsthal = generateJacobsthal(pend.size());
    std::vector<bool> inserted(pend.size(), false);

    for (size_t i = 0; i < jacobsthal.size(); ++i) {
        int idx = jacobsthal[i];
        if (static_cast<size_t>(idx) < pend.size() && !inserted[idx]) {
            std::deque<int>::iterator insertIt = std::lower_bound(mainChain.begin(), mainChain.end(), pend[idx]);
            mainChain.insert(insertIt, pend[idx]);
            inserted[idx] = true;
        }
    }

    for (size_t i = 0; i < pend.size(); ++i) {
        if (!inserted[i]) {
            std::deque<int>::iterator insertIt = std::lower_bound(mainChain.begin(), mainChain.end(), pend[i]);
            mainChain.insert(insertIt, pend[i]);
        }
    }
}

void PmergeMe::fordJohnsonSortVector(std::vector<int>& arr) {
    size_t n = arr.size();
    if (n <= 1) return;

    std::vector<int> mainChain;
    std::vector<int> pend;

    for (size_t i = 0; i + 1 < n; i += 2) {
        if (arr[i] > arr[i + 1]) {
            std::swap(arr[i], arr[i + 1]);
        }
        mainChain.push_back(arr[i]);
        pend.push_back(arr[i + 1]);
    }

    if (n % 2 == 1) {
        mainChain.push_back(arr[n - 1]);
    }

    if (mainChain.size() > 1) {
        fordJohnsonSortVector(mainChain);
    }

    insertWithJacobsthalVector(mainChain, pend);

    arr = mainChain;
}

void PmergeMe::fordJohnsonSortDeque(std::deque<int>& arr) {
    size_t n = arr.size();
    if (n <= 1) return;

    std::deque<int> mainChain;
    std::deque<int> pend;

    for (size_t i = 0; i + 1 < n; i += 2) {
        if (arr[i] > arr[i + 1]) {
            std::swap(arr[i], arr[i + 1]);
        }
        mainChain.push_back(arr[i]);
        pend.push_back(arr[i + 1]);
    }

    if (n % 2 == 1) {
        mainChain.push_back(arr[n - 1]);
    }

    if (mainChain.size() > 1) {
        fordJohnsonSortDeque(mainChain);
    }

    insertWithJacobsthalDeque(mainChain, pend);

    arr = mainChain;
}

void PmergeMe::mergeInsertionSortVector(std::vector<int>& arr) {
    fordJohnsonSortVector(arr);
}

void PmergeMe::mergeInsertionSortDeque(std::deque<int>& arr) {
    fordJohnsonSortDeque(arr);
}

void PmergeMe::sortVector(char** argv) {
    parseInput(argv, _vector);
    printBefore(_vector);

    std::clock_t start = std::clock();
    mergeInsertionSortVector(_vector);
    std::clock_t end = std::clock();

    _vectorTime = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
    printAfter(_vector);
}

void PmergeMe::sortDeque(char** argv) {
    parseInput(argv, _deque);

    std::clock_t start = std::clock();
    mergeInsertionSortDeque(_deque);
    std::clock_t end = std::clock();

    _dequeTime = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
}