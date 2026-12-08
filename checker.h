#ifndef PASSWORDCHECKER_CHECKER_H_
#define PASSWORDCHECKER_CHECKER_H_

#include <string>

class Checker {
    private:
        std::string password_;
    public:
        Checker() = default;
        Checker(std::string password): password_(password){};
        bool lower_usage();
        bool upper_usage();
        bool digits_usage();
        bool symbols_usage();
        int character_pattern();
        double calculate_entropy(const int& length);
        void check_entropy();
        void check_strength();
};

#endif //PASSWORDCHECKER_CHECKER_H_