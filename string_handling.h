#ifndef PASSWORDCHECKER_STRINGHANDLING_H_
#define PASSWORDCHECKER_STRINGHANDLING_H_

#include <string>

class StringHandling {
    public:
        StringHandling() {};
        std::pair<std::string, int> input_to_int();
        bool check_yes_no(const std::string& message);
        int ask_menu_option();
        int ask_generator_option();
        int ask_length_option();
        int ask_multipe_generator_option();
        std::string ask_character_usage();
        std::string ask_user_password();
};

#endif //PASSWORDCHECKER_STRINGHANDLING_H_