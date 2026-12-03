#ifndef PASSWORDCHECKER_STRINGHANDLING_H_
#define PASSWORDCHECKER_STRINGHANDLING_H_

#include <iostream>
#include <algorithm>

class StringHandling {
    public:
        StringHandling() {};
        int ask_generator_option();
        int ask_length_option();
        int ask_multipe_generator_option();
        std::pair<std::string, int> ask_character_usage();
        std::pair<std::string, int> input_to_int();
        bool check_yes_no(const std::string &message);
};

#endif //PASSWORDCHECKER_STRINGHANDLING_H_