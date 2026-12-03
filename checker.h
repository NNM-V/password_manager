#ifndef PASSWORDCHECKER_CHECKER_H_
#define PASSWORDCHECKER_CHECKER_H_

#include <iostream>
#include <cmath>

class Checker {
    public:
        Checker() {};
        void check_entropy(double character_usage, const int &length);
        void check_strength(const std::string &password);
};

#endif //PASSWORDCHECKER_CHECKER_H_