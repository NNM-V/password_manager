#include "string_handling.h"
#include "generator.h"
#include "checker.h"

#include <iostream>

using namespace std;

void ask_generator_option(){

}

int main(){
    cout << "*****************************" << endl;
    cout << "*** Password Generator ***" << endl;
    cout << "*****************************\n" << endl;

    StringHandling string_handling;

    // Get user input for single/multi password generation option
    string generator_input;
    int generator_num = 0;
    // Repeat while the user input is empty or when value is not 1 or 2
     do{
        cout << "Choose the generating option by typing in the number: " << endl;
        cout << "1. Single generation" << "\n" << "2. Multiple generation" << endl;
        //Get user input and convert input to string
        auto [input, input_to_num] = string_handling.input_to_int();
        generator_input = input;
        generator_num = input_to_num;
        if(generator_num != 1 && generator_num != 2){
            cout << "invalid input.\n" << endl;
        }
    }while(generator_input.empty() || (generator_num != 1 && generator_num != 2));

    // Output string based on selected option
    if(generator_num == 1){
        cout << "1. Single generation\n" << endl;
    }else if(generator_num == 2){
        cout << "2. Multiple generation\n" << endl;
    }
    
    // Get user input to decide the length of the password
    string length_input;
    int lenght = 0;
    // Repeat while the user input is empty or while the input is out of range
    // Criteria for the length of password is based on National Institude of Standards and Technology
    do{
        cout << "Input the desired password length (between 8-65 characters): "<<endl;
        //Get user input and convert input to string
        auto [input, input_to_num] = string_handling.input_to_int();
        length_input = input;
        lenght = input_to_num;
        if(lenght < 8 || lenght > 65){
            cout << "invalid input.\n" << endl;
        }
    }while(length_input.empty() || (lenght < 8 || lenght > 65) );
    
    // Output string based on selected length
    cout << "Length of password: " << lenght << "\n" << endl;

    // Get user input to decide which type of characters to use in password generation
    string characters;
    const string lower_case = "abcdefghijklmnopqrstuvwxyz";
    const string upper_case = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const string digits = "0123456789";
    const string special_char = "!@#$%^&*";
    double characters_usage = 0;
    // Repeat while the "characters" string is empty
    while (true)
    {
        // Ask if user wants to use lower case
        if(string_handling.ask_character_usage("Use lower case? (Y/N):") == true){
            characters += lower_case;
            characters_usage += 26;
        }
        // Ask if user wants to use upper case
        if(string_handling.ask_character_usage("Use upper case? (Y/N):") == true){
            characters += upper_case;
            characters_usage += 26;
        }
        // Ask if user wants to use digits
        if(string_handling.ask_character_usage("Use digits? (Y/N):") == true){
            characters += digits;
            characters_usage += 10;
        }
        // Ask if user wants to use special character
        if(string_handling.ask_character_usage("Use symbols?(!@#$%^&*) (Y/N):") == true){
            characters += special_char;
            characters_usage += 8;
        }
        // Output error message if characters string is empty
        if(characters.empty()){
            cout << "Unable to generate password. Choose at least one character" << endl;
            characters.clear();
            continue;
        }else{
            break;
        }
    }
    
    Generator generator;
    Checker checker;

    // Generate check the strength of password based on generating option
    if(generator_num == 1){
        // Generate single password
        const string password = generator.generate_password(characters, lenght);

        // Output password
        cout << "\n" << "==== Password generated!! ====\n" << endl;
        cout << password << "\n" << endl;
        cout << "===============================\n" << endl;
        checker.check_entropy(characters_usage, lenght);
        // Check the strength of the password and output string if there is any warning or caution
        checker.check_strength(password);
    }else if(generator_num == 2){
        // Get user input to set the amount of password to generate
        string passwords_input;
        int passwords_num = 0;
        // Repeat while the user input is empty or while the input is out of range
        do{
            cout << "Input the number of passwords to generate between 1-10: "<<endl;
            //Get user input and convert input to string
            auto [input, input_to_num] = string_handling.input_to_int();
            passwords_input = input;
            passwords_num = input_to_num;
            if(passwords_num <= 0 || passwords_num > 10){
                cout << "invalid input.\n" << endl;
            }
        }while(passwords_input.empty() || (passwords_num <= 0 || passwords_num > 10) );

        // Generate multiple password
        vector<string> passwords = generator.generate_multi_password(characters, lenght, passwords_num);

        // Output password
        cout << "\n" << "==== Password generated!! ====\n" << endl;
        for(auto password : passwords){
            cout << password << "\n" << endl;
        }
        cout << "===============================\n" << endl;
        checker.check_entropy(characters_usage, lenght);
        // Check the strength of the password and output string if there is any warning or caution
        for(auto password : passwords){
            checker.check_strength(password);
        }
    }

    return 0;
}