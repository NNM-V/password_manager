#include "string_handling.h"

using namespace std;

pair<std::string, int> StringHandling::input_to_int(){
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
        cout << "invalid input.\n" << endl;
        num = 0;
    }

    return {input, num};
}

bool StringHandling::ask_character_usage(const std::string &message){
    // Get user input and return character type usage
    string input;
    bool character_usage = false;
    // Repeat while the user input is empty or while the input is not yes or no
    do{
        cout << message << endl;
        getline(cin, input);

        if(input == "Y" || input == "y"){
            // Set character type usage to true
            character_usage = true;
            break;
        }else if(input == "N" || input == "n"){
            // Set character type usage to false
            character_usage = false;
        }else{
            cout << "invalid input.\n" << endl;
        }
    }while(input.empty() || input != "Y" && input != "y" && input != "N" && input != "n");

    return character_usage;
}