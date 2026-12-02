#ifndef PASSWORDCHECKER_STRINGHANDLING_H_
#define PASSWORDCHECKER_STRINGHANDLING_H_

#include <iostream>
#include <algorithm>

class StringHandling {
    public:
        StringHandling(){};
        std::pair<std::string, int> input_to_int();
        bool ask_character_usage(const std::string &message);
};

#endif //PASSWORDCHECKER_STRINGHANDLING_H_