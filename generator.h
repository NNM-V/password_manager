#ifndef PASSWORDCHECKER_GENERATOR_H_
#define PASSWORDCHECKER_GENERATOR_H_

#include <iostream>
#include <random>
#include <vector>

class Generator {
    private:
        //　PRNG
        std::mt19937 engine_;
    public:
        // Create instance of seed
        Generator():engine_(std::random_device{}()) {};
        std::pair<std::string, int> character_usage();
        std::string generate_single_password(const std::string &characters, const int length);
        std::vector<std::string> generate_multi_password(const std::string &characters, const int length, const int passwords_num);
};

#endif //PASSWORDCHECKER_GENERATOR_H_