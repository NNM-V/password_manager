#include "string_handling.h"
#include "generator.h"
#include "checker.h"
#include "checker_zxcvbn.h"

#include <iostream>

using namespace std;

int main() {
    cout << "**************************************" << endl;
    cout << "*** Password Generator and Checker ***" << endl;
    cout << "**************************************" << endl;
    cout << '\n';

    StringHandling string_handling;
    Generator generator;

    int menu_num = string_handling.ask_menu_option();

    // Output string based on selected option
    if(menu_num == 1) {
        cout << "**************************" << endl;
        cout << "*** Password Generator ***" << endl;
        cout << "**************************" << endl;
        cout << '\n';

        // Get generating option from user input
        int generator_num = string_handling.ask_generator_option();
        // Get length setting for password from user input
        int length = string_handling.ask_length_option();
        // Get character usage for password and number of pattern for entropy calculation
        string characters = string_handling.ask_character_usage();

        // Generate check the strength of password based on generating option
        if(generator_num == 1) {
            // Generate single password
            const string password = generator.generate_single_password(characters, length);

            // Output password
            cout << "==== Password generated!! ====" << endl;
            cout << '\n';
            cout << password << endl;
            cout << '\n';
            cout << "===============================" << endl;
            cout << '\n';

            Checker checker(password);
            // Calculate entropy
            double d = checker.calculate_entropy(length);
            checker.check_entropy(d);
            // Check the strength of the password and output string if there is any warning or caution
            checker.check_strength();
        }else if(generator_num == 2) {
            // Get amount of password to generate from user input
            int passwords_num = string_handling.ask_multipe_generator_option();

            // Generate multiple password
            vector<string> passwords = generator.generate_multi_password(characters, length, passwords_num);

            // Output password
            cout << "\n" << "==== Password generated!! ====" << endl;
            for(const auto &password : passwords) {
                cout << password << endl;
                cout << '\n';
            }
            cout << "===============================" << endl;
            cout << '\n';

            // Calculate entropy
            Checker checker(passwords[0]);
            // Calculate entropy
            double d = checker.calculate_entropy(length);
            checker.check_entropy(d);

            // Check the strength of the password and output string if there is any warning or caution
            for(const auto &password : passwords) {
                Checker checker(password);
                // Check the strength of the password and output string if there is any warning or caution
                checker.check_strength();
            }
        }
    }else if(menu_num == 2) {
        cout << "*********************************" << endl;
        cout << "*** Password Strength Checker ***" << endl;
        cout << "*********************************" << endl;
        cout << '\n';

        string password = string_handling.ask_user_password();
        Checker_Zxcvbn zxcvbn(password);
         // Check the strength of the password and output string if there is any warning or caution
        zxcvbn.check_zxcbn_dict();
        // Check the strength against crack time
        zxcvbn.check_zxcbn_crack();
    }

    return 0;
}