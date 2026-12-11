#include "string_handling.h"

#include <iostream>
#include <algorithm>

using namespace std;

pair<std::string, int> StringHandling::input_to_int() {
    // Get user input
    string input;
    getline(cin, input);

    // Find non-digit string from input and erase
    auto is_digit = remove_if(input.begin(), input.end(), [](char c) {return !isdigit(c);});
    input.erase(is_digit, input.end());
    
    // Convert string to int
    int num;
    try{
        num = stoi(input);
    }catch(...){
        cout << "invalid input." << endl;
        cout << '\n';
        num = 0;
    }

    return {input, num};
}

bool StringHandling::check_yes_no(const std::string& message) {
    // Get user input and return character type usage
    string input;
    bool yes = false;

    // Repeat while the user input is empty or while the input is not yes or no
    do{
        cout << message << endl;
        getline(cin, input);

        if(input == "Y" || input == "y") {
            // Set character type usage to true
            yes = true;
            break;
        }else if(input == "N" || input == "n") {
            // Set character type usage to false
            yes = false;
        }else{
            cout << "invalid input." << endl;
            cout << '\n';
        }
    }while(input.empty() || input != "Y" && input != "y" && input != "N" && input != "n");

    return yes;
}

int StringHandling::ask_menu_option() {
    // Get user input for single/multi password generation option
    string menu;
    int menu_num = 0;

    // Repeat while the user input is empty or when value is not 1 or 2
     do{
        cout << "Choose the function to use:" << endl;
        cout << "1: Password Generator 2: Password Strength Checker" << endl;
        //Get user input and convert input to string
        auto [input, input_to_num] = input_to_int();
        menu = input;
        menu_num = input_to_num;
        if(menu_num != 1 && menu_num != 2) {
            cout << "invalid input." << endl;
            cout << '\n';
        }
    }while(menu.empty() || (menu_num != 1 && menu_num != 2));

    return menu_num;
}

int StringHandling::ask_generator_option() {
    // Get user input for single/multi password generation option
    string generator_input;
    int generator_num = 0;

    // Repeat while the user input is empty or when value is not 1 or 2
     do{
        cout << "Choose the generating option by typing in the number: " << endl;
        cout << "1. Single generation 2. Multiple generation" << endl;
        //Get user input and convert input to string
        auto [input, input_to_num] = input_to_int();
        generator_input = input;
        generator_num = input_to_num;
        if(generator_num != 1 && generator_num != 2) {
            cout << "invalid input." << endl;
            cout << '\n';
        }
    }while(generator_input.empty() || (generator_num != 1 && generator_num != 2));

    // Output string based on selected option
    if(generator_num == 1) {
        cout << '\n';
        cout << "1. Single generation" << endl;
        cout << '\n';
    }else if(generator_num == 2) {
        cout << '\n';
        cout << "2. Multiple generation" << endl;
        cout << '\n';
    }

    return generator_num;
}

int StringHandling::ask_length_option(){
    // Get user input to decide the length of the password
    string length_input;
    int length = 0;

    // Repeat while the user input is empty or while the input is out of range
    // Criteria for the length of password is based on National Institude of Standards and Technology
    do{
        cout << "Input the desired password length (between 8-65 characters):"<<endl;
        //Get user input and convert input to string
        auto [input, input_to_num] = input_to_int();
        length_input = input;
        length = input_to_num;
        if(length < 8 || length > 65) {
            cout << "invalid input." << endl;
            cout << '\n';
        }
    }while(length_input.empty() || (length < 8 || length > 65) );
    
    // Output string based on selected length
    cout << '\n';
    cout << "Length of password: " << length << endl;
    cout << '\n';

    return length;
}

int StringHandling::ask_multipe_generator_option(){
    // Get user input to set the amount of password to generate
    string passwords_input;
    int passwords_num = 0;

    // Repeat while the user input is empty or while the input is out of range
    do{
        cout << "Input the number of passwords to generate between 1-10:"<< endl;
        //Get user input and convert input to string
        auto [input, input_to_num] = input_to_int();
        passwords_input = input;
        passwords_num = input_to_num;
        if(passwords_num <= 0 || passwords_num > 10) {
            cout << "invalid input." << endl;
            cout << '\n';
        }
    }while(passwords_input.empty() || (passwords_num <= 0 || passwords_num > 10) );

    return passwords_num;
}

string StringHandling::ask_character_usage(){
    // Get user input to decide which type of characters to use in password generation
    string characters;
    const string lower_case = "abcdefghijklmnopqrstuvwxyz";
    const string upper_case = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const string digits = "0123456789";
    const string symbols = "!@#$%^&*";

    // Repeat while the "characters" string is empty
    while (true)
    {
        // Ask if user wants to use lower case
        if(check_yes_no("Use lower case? (Y/N):") == true) {
            characters += lower_case;
        }
        // Ask if user wants to use upper case
        if(check_yes_no("Use upper case? (Y/N):") == true) {
            characters += upper_case;
        }
        // Ask if user wants to use digits
        if(check_yes_no("Use digits? (Y/N):") == true) {
            characters += digits;
        }
        // Ask if user wants to use symbols
        if(check_yes_no("Use symbols?(!@#$%^&*) (Y/N):") == true) {
            characters += symbols;
        }
        // Output error message if characters string is empty
        if(characters.empty()) {
            cout << "Unable to generate password. Choose at least one character" << endl;
            characters.clear();
            continue;
        }else{
            cout << '\n';
            break;
        }
    }

    return characters;
}

string StringHandling::ask_user_password() {
    // Get user input to set the amount of password to generate
    string input;

    // Repeat while the user input is empty or while the input is out of range
    do{
        cout << "Input your password you desire to check:"<< endl;
        //Get user input and convert input to string
        getline(cin, input);
    }while(input.empty());

    // Output password
    cout << '\n';
    cout << "Check password: " << input << endl;
    cout << '\n';

    return input;
}