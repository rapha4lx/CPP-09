#ifndef RPN_HPP
#define RPN_HPP

#include <stack>
#include <string>
#include <stdexcept>
#include <sstream>
#include <cctype>

class RPN {
public:
    RPN();
    RPN(const RPN& other);
    RPN& operator=(const RPN& other);
    ~RPN();

    int evaluate(const std::string& expression);

private:
    std::stack<int> _stack;
    bool isOperator(char c) const;
    int applyOperator(int a, int b, char op) const;
    void validateExpression(const std::string& expression) const;
};

#endif