#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN& other) : _stack(other._stack) {}

RPN& RPN::operator=(const RPN& other) {
    if (this != &other) {
        _stack = other._stack;
    }
    return *this;
}

RPN::~RPN() {}

bool RPN::isOperator(char c) const {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int RPN::applyOperator(int a, int b, char op) const {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) {
                throw std::runtime_error("Division by zero");
            }
            return a / b;
        default:
            throw std::runtime_error("Invalid operator");
    }
}

void RPN::validateExpression(const std::string& expression) const {
    if (expression.empty()) {
        throw std::runtime_error("Empty expression");
    }

    int operandCount = 0;
    int operatorCount = 0;

    for (size_t i = 0; i < expression.length(); ++i) {
        char c = expression[i];
        if (std::isspace(c)) continue;
        if (std::isdigit(c)) {
            while (i + 1 < expression.length() && std::isdigit(expression[i + 1])) {
                ++i;
            }
            ++operandCount;
        } else if (isOperator(c)) {
            ++operatorCount;
        } else {
            throw std::runtime_error("Invalid token");
        }
    }

    if (operandCount != operatorCount + 1) {
        throw std::runtime_error("Invalid expression: incorrect number of operands");
    }
}

int RPN::evaluate(const std::string& expression) {
    validateExpression(expression);

    while (!_stack.empty()) {
        _stack.pop();
    }

    std::istringstream iss(expression);
    std::string token;

    while (iss >> token) {
        if (token.length() == 1 && isOperator(token[0])) {
            if (_stack.size() < 2) {
                throw std::runtime_error("Not enough operands");
            }
            int b = _stack.top(); _stack.pop();
            int a = _stack.top(); _stack.pop();
            int result = applyOperator(a, b, token[0]);
            _stack.push(result);
        } else {
            std::istringstream issToken(token);
            int value;
            if (!(issToken >> value) || !(issToken >> std::ws).eof()) {
                throw std::runtime_error("Invalid token");
            }
            _stack.push(value);
        }
    }

    if (_stack.size() != 1) {
        throw std::runtime_error("Invalid expression");
    }

    return _stack.top();
}