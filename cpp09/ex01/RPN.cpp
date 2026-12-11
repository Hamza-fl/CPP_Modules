#include "RPN.hpp"

RPN::RPN() {}

RPN::RPN(const RPN &other) : stack(other.stack) {}

RPN& RPN::operator=(const RPN &other) {
    if (this != &other)
        stack = other.stack;
    return *this;
}

RPN::~RPN() {}

bool RPN::isOperatorToken(const std::string &token) {
    
    return (token.size() == 1 && (token[0] == '+' ||
            token[0] == '-' || token[0] == '*' ||
            token[0] == '/'));
}

bool RPN::isNumberToken(const std::string &token) {

    return token.size() == 1 &&
        std::isdigit(static_cast<unsigned char>(token[0]));
}

double RPN::applyOperator(double a, double b, char op) const {
    double result = 0;
    switch (op) {
        case '+':
            result = a + b;
            break;
        case '-':
            result = a - b;
            break;
        case '*':
            result = a * b;
            break;
        case '/':
            if (b == 0)
                throw std::runtime_error("division by zero");
            result = a / b;
            break;
        default:
            throw std::runtime_error("unknow operator");
    }
    return result;
}

void RPN::processToken(const std::string &token) {
    if (isNumberToken(token)) {
        if (token.size() != 1)
            throw std::runtime_error("invalid token => " + token);
        stack.push(token[0] - '0');
        return ;
    }
    if (isOperatorToken(token)) {
        if (stack.size() < 2)
            throw std::runtime_error("not enough operands");
        double b = stack.top();
        stack.pop();
        double a = stack.top();
        stack.pop();

        stack.push(applyOperator(a, b, token[0]));
        return ;
    }
    throw std::runtime_error("invalid token => " + token);
}

double RPN::evaluate(const std::string &expression) {
    while(!stack.empty())
        stack.pop();
    std::istringstream ss(expression);
    std::string token;
    bool readAny = false;
    while (ss >> token) {
        readAny = true;
        processToken(token);
    }
    if (!readAny)
        throw std::runtime_error("empty expression");
    if (stack.size() != 1)
        throw std::runtime_error("malformed expression");
    return stack.top();
}