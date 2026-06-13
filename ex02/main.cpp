#include "PmergeMe.hpp"
#include <iostream>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: ./PmergeMe <numbers>" << std::endl;
        return 1;
    }

    try {
        PmergeMe pmerge;
        pmerge.sortVector(argv);
        pmerge.sortDeque(argv);
        pmerge.printTiming();
    } catch (const std::exception&) {
        std::cerr << "Error" << std::endl;
        return 1;
    }

    return 0;
}