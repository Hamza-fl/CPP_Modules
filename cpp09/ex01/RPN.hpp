#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <stack>
#include <cctype>
#include <sstream>
#include <stdexcept>
#include <climits>
#include <list>


class RPN {
    private:
        std::stack<double, std::list<double> > stack;

        void        processToken(const std::string &token);
        double        applyOperator(double a, double b, char op) const;
        static bool isNumberToken(const std::string &token);
        static bool isOperatorToken(const std::string &token);
    public:
        RPN();
        RPN(const RPN &other);
        RPN& operator=(const RPN &other);
        ~RPN();

        double    evaluate(const std::string &expression);

};


#endif