#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <iostream>
#include <ctime>
#include <algorithm>
#include <stdexcept>
#include <limits>

class PmergeMe {
public:
    PmergeMe();
    PmergeMe(const PmergeMe& other);
    PmergeMe& operator=(const PmergeMe& other);
    ~PmergeMe();

    void sortVector(char** argv);
    void sortDeque(char** argv);
    void printTiming() const;

private:
    std::vector<int> _vector;
    std::deque<int> _deque;
    double _vectorTime;
    double _dequeTime;

    void parseInput(char** argv, std::vector<int>& container);
    void parseInput(char** argv, std::deque<int>& container);
    void validateInput(const std::vector<int>& container) const;
    void validateInput(const std::deque<int>& container) const;
    void printBefore(const std::vector<int>& container) const;
    void printAfter(const std::vector<int>& container) const;

    void mergeInsertionSortVector(std::vector<int>& arr);
    void mergeInsertionSortDeque(std::deque<int>& arr);

    void fordJohnsonSortVector(std::vector<int>& arr);
    void fordJohnsonSortDeque(std::deque<int>& arr);

    std::vector<int> generateJacobsthal(size_t n) const;
    void insertWithJacobsthalVector(std::vector<int>& mainChain, const std::vector<int>& pend);
    void insertWithJacobsthalDeque(std::deque<int>& mainChain, const std::deque<int>& pend);
};

#endif