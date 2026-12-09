#ifndef PASSWORDCHECKER_CHECKER_H_
#define PASSWORDCHECKER_CHECKER_H_

#include <string>

class Checker {
    private:
        std::string password_;
        bool lower_;
        bool upper_;
        bool digits_;
        bool symbols_;
    public:
        Checker() = default;
        Checker(std::string password): 
                    password_(password),
                    lower_(false),
                    upper_(false),
                    digits_(false),
                    symbols_(false){
                        lower_usage();
                        upper_usage();
                        digits_usage();
                        symbols_usage();
                    };
        bool lower_usage();
        bool upper_usage();
        bool digits_usage();
        bool symbols_usage();
        void usage();
        int character_pattern();
        double calculate_entropy(const int& length);
        void check_entropy();
        void check_strength();
};

#endif //PASSWORDCHECKER_CHECKER_H_