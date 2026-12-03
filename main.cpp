#include "string_handling.h"
#include "generator.h"
#include "checker.h"

#include <iostream>

using namespace std;

int main() {
    cout << "*****************************" << endl;
    cout << "*** Password Generator ***" << endl;
    cout << "*****************************\n" << endl;

    StringHandling string_handling;
    
    // Get generating option from user input
    int generator_num = string_handling.ask_generator_option();
    // Get length setting for password from user input
    int length = string_handling.ask_length_option();
    // Get character usage for password and number of pattern for entropy calculation
    auto [characters, pattern] = string_handling.ask_character_usage();
    
    Generator generator;
    Checker checker;

    // Generate check the strength of password based on generating option
    if(generator_num == 1) {
        // Generate single password
        const string password = generator.generate_single_password(characters, length);

        // Output password
        cout << "\n" << "==== Password generated!! ====\n" << endl;
        cout << password << "\n" << endl;
        cout << "===============================\n" << endl;

        // Calculate entropy
        checker.check_entropy(pattern, length);
        // Check the strength of the password and output string if there is any warning or caution
        checker.check_strength(password);
    }else if(generator_num == 2) {
        // Get amount of password to generate from user input
        int passwords_num = string_handling.ask_multipe_generator_option();

        // Generate multiple password
        vector<string> passwords = generator.generate_multi_password(characters, length, passwords_num);

        // Output password
        cout << "\n" << "==== Password generated!! ====\n" << endl;
        for(const auto &password : passwords) {
            cout << password << "\n" << endl;
        }
        cout << "===============================\n" << endl;

        // Calculate entropy
        checker.check_entropy(pattern, length);
        // Check the strength of the password and output string if there is any warning or caution
        for(const auto &password : passwords) {
            checker.check_strength(password);
        }
    }

    return 0;
}