#include <iostream>
#include <random>
#include <algorithm>
#include <vector>

using namespace std;

string generate_password(const string &characters, const int length, mt19937 engine){
    // Process random string to discrete uniform distribution
    uniform_int_distribution<> dist(0, characters.size() - 1);
    string password;
    // Generate random string based on distribution
    // Add random string to "password" string to create configured length of password configured
    for (size_t i = 0; i < length; ++i) {
        password += characters[dist(engine)];
    }

    return password;
}

vector<string> generate_multi_password(const string &characters, const int length, mt19937 engine, const int passwords_num){
    // Process random string to discrete uniform distribution
    uniform_int_distribution<> dist(0, characters.size() - 1);
    string random_string;
    vector<string> passwords;
    // Generate random string based on number of password to generate
    for(size_t i = 0; i < passwords_num; i++){
        // Generate random string based on distribution
        // Add random string to "password" string to create length of password configured
        for(size_t i = 0; i < length; ++i){
            random_string += characters[dist(engine)];
        }
        // Add generated password to vector
        passwords.push_back(random_string);
        // Clear string for next loop
        random_string.clear();
    }

    return passwords;
}

void check_strength(const string &password){
    // Check if each character type is used in the password
    bool lower = false;
    bool upper = false;
    bool digit = false;
    bool symbol = false;
    for(char c : password){
        // Check if the char is lower case
        if(islower(c)){
            lower = true;
        }
        // Check if the char is upper case
        if(isupper(c)){
            upper = true;
        }
        // Check if the char is digit
        if(isdigit(c)){
            digit = true;
        }
        // Check if the char is special character
        if(c == '!' || c == '@' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*'){
            symbol = true;
        }
    }

    // Add weakness level if each character type is not used
    string weakness_str;
    int weakness_level = 0;
    if(lower == false || upper == false || digit == false || symbol == false){
        // Check if the lower case is not used
        if(lower == false){
            weakness_str += "・No lower case letters\n";
            weakness_level += 1;
        }
        // Check if the upper case is not used
        if(upper == false){
            weakness_str += "・No upper case letters\n";
            weakness_level += 1;
        }
        // Check if the digits are not used
        if(digit == false){
            weakness_str += "・No digits\n";
            weakness_level += 1;
        }
        // Check if the special case is not used
        if(symbol == false){
            weakness_str += "・No symbols\n";
            weakness_level += 1;
        }
    }

    // Change message depending on weakness level or length of password
    // Output Warning if password length is under 15
    // Criteria for the length of password is based on National Institude of Standards and Technology
    int password_len = password.length();
    if (password_len < 15){
        cout << "** !!Warning!! ** The password " << "\"" << password << "\"" << " is too weak with the following reason:\n" << endl;
        cout << "・Password is recommended to be longer than 15 characters" <<endl;
        // Output string if weakness level is 1 or above
        if(weakness_level >= 1){
            cout << weakness_str << endl;
            cout << "Please change your password immediately\n" << endl;
        }else{
            cout << "\n" << "Please change your password immediately\n" << endl;
        }
    }else{
        if(weakness_level >= 3){
            // Output Warning if weakness level is 3 or above
            cout << "** !!Warning!! ** The password " << "\"" << password << "\"" << " is too weak with the following reason:\n" << endl;
            cout << weakness_str << endl;
            cout << "Please change your password immediately\n" << endl;
        }else if(weakness_level >= 1 && weakness_level < 3){
            // Output Caution if weakness level is more than 1 but lower than 3
            cout << "** Caution ** The password "<< "\"" << password << "\"" << " is not strong enough with following reason:\n" << endl;
            cout << weakness_str << endl;
        }else{
            // Return nothing if weakness level is 0
            return;
        }
    }
    

        /*
        // Change message depending on weakness level or length of password
        if (password_len < 15 || weakness_level >= 3){
            cout << "** !!Warning!! ** The password " << "\"" << password << "\"" << " is too weak with the following reason:\n" << endl;

            if(password_len < 15 && weakness_level >= 3){
                // Output Warning if password length is under 15 and if weakness level is 3 or above
                cout << length_warning <<endl;
                cout << weakness_str << endl;
            }else if(password_len < 15){
                // Output Warning if password length is under 15
                cout << length_warning << "\n" <<endl;
            }else if(weakness_level >= 3){
                // Output Warning if weakness level is 3 or above
                cout << weakness_str << endl;
            }

            cout << "Please change your password immediately\n" << endl;
        }else if(password_len >= 15 && (weakness_level >= 1 && weakness_level < 3)){
            // Output Caution if weakness level is more than 1 but lower than 3
            cout << "** Caution ** The password "<< "\"" << password << "\"" << " is not strong enough with following reason:\n" << endl;
            cout << weakness_str << endl;
        }else{
            // Return nothing if weakness level is 0
            return;
        }
    }
        */

    return;
}

pair<string, int> input_to_int(){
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
        num = 0;
    }

    return {input, num};
}

bool ask_character_usage(const string &message){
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
            cout << "invalid input." << endl;
        }
    }while(input.empty() || input != "Y" && input != "y" && input != "N" && input != "n");

    return character_usage;
}

int main(){
    // Get user input for single/multi password generation option
    string generator_input;
    int generator_num = 0;
    // Repeat while the user input is empty or when value is 0
     do{
        cout << "Choose the generating option by typing in the number: " << endl;
        cout << "1. Single generation" << "\n" << "2. Multiple generation" << endl;
        //Get user input and convert input to string
        auto [input, input_to_num] = input_to_int();
        generator_input = input;
        generator_num = input_to_num;
    }while(generator_input.empty() || generator_num == 0);

    // Output string based on selected option
    if(generator_num == 1){
        cout << "1. Single generation" << endl;
    }else if(generator_num == 2){
        cout << "2. Multiple generation" << endl;
    }else{
        generator_num = 0;
        cout << "invalid input." << endl;
    }

    // Get user input to decide the length of the password
    string length_input;
    int lenght = 0;
    // Repeat while the user input is empty or while the input is out of range
    // Criteria for the length of password is based on National Institude of Standards and Technology
    do{
        cout << "Input the length of the password between 8-65: "<<endl;
        //Get user input and convert input to string
        auto [input, input_to_num] = input_to_int();
        length_input = input;
        lenght = input_to_num;
    }while(length_input.empty() || (lenght < 8 || lenght > 65) );
    
    // Output string based on selected length
    cout << "Length of password: " << lenght << endl;

    // Get user input to decide which type of characters to use in password generation
    string characters;
    const string lower_case = "abcdefghijklmnopqrstuvwxyz";
    const string upper_case = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const string digits = "0123456789";
    const string special_char = "!@#$%^&*";
    // Repeat while the "characters" string is empty
    while (true)
    {
        // Ask if user wants to use lower case
        if(ask_character_usage("Use lower case? (Y/N):") == true){
            characters += lower_case;
        }
        // Ask if user wants to use upper case
        if(ask_character_usage("Use upper case? (Y/N):") == true){
            characters += upper_case;
        }
        // Ask if user wants to use digits
        if(ask_character_usage("Use digits? (Y/N):") == true){
            characters += digits;
        }
        // Ask if user wants to use special character
        if(ask_character_usage("Use special character? (Y/N):") == true){
            characters += special_char;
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

    // Create instance of seed
    random_device seed_gen;
    //　PRNG
    mt19937 engine(seed_gen());
    
    // Generate check the strength of password based on generating option
    if(generator_num == 1){
        // Generate single password
        const string password = generate_password(characters, lenght, engine);

        // Output password
        cout << "\n" << "==== Password generated!! ====\n" << endl;
        cout << password << "\n" << endl;
        cout << "===============================\n" << endl;

        // Check the strength of the password and output string if there is any warning or caution
        check_strength(password);
    }else if(generator_num == 2){
        // Get user input to set the amount of password to generate
        string passwords_input;
        int passwords_num = 0;
        // Repeat while the user input is empty or while the input is out of range
        do{
            cout << "Input the number of passwords to generate between 1-10: "<<endl;
            //Get user input and convert input to string
            auto [input, input_to_num] = input_to_int();
            passwords_input = input;
            passwords_num = input_to_num;
        }while(passwords_input.empty() || (passwords_num <= 0 || passwords_num > 10) );

        // Generate multiple password
        vector<string> passwords = generate_multi_password(characters, lenght, engine, passwords_num);

        // Output password
        cout << "\n" << "==== Password generated!! ====\n" << endl;
        for(auto password : passwords){
            cout << password << "\n" << endl;
        }
        cout << "===============================\n" << endl;
        
        // Check the strength of the password and output string if there is any warning or caution
        for(auto password : passwords){
            check_strength(password);
        }
    }

    return 0;
}