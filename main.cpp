#include <iostream>
#include <random>
#include <algorithm>
#include <vector>
#include <cmath>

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

void check_entropy(double character_usage, const int &length){
    double entropy = log2(character_usage) * length;

    if(entropy >= 100){
        cout << "Password strength: Very strong" << endl;
        cout << "Entropy: " << entropy << " bit" << " (100 and up:Very strong 99-75:Strong 74-72:Weak 71-0: Weak)\n" <<endl;
    }else if(entropy >= 75){
        cout << "Password strength: Strong" << endl;
        cout << "Entropy: " << entropy << " bit" << " (100 and up:Very strong 99-75:Strong 74-72:Weak 71-0: Weak)\n" <<endl;
    }else if(entropy >= 72){
        cout << "Password strength: Weak" << endl;
        cout << "Entropy: " << entropy << " bit" << " (100 and up:Very strong 99-75:Strong 74-72:Weak 71-0: Weak)\n" <<endl;
        cout << "The password is weak. Entropy is recommended to be higher than 75 bit.\n" << endl;
    }else{
        cout << "Password strength: Very weak" << endl;
        cout << "Entropy: " << entropy << " bit" << " (100 and up:Very strong 99-75:Strong 74-72:Weak 71-0: Weak)\n" <<endl;
        cout << "The password is too weak and predictable. Please change the password." << endl;
        cout << "Entropy is recommended to be higher than 75 bit.\n" << endl;
    }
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

    int password_len = password.length();
    if(password_len < 15 || lower == false || upper == false || digit == false || symbol == false){
        cout << "Password " << "\"" << password << "\"" << " migth be easily predicted by following reason:" << endl;
        // Check if the lower case is not used
        if(lower == false){
            cout << "・No lower case" <<endl;
        }
        // Check if the upper case is not used
        if(upper == false){
            cout << "・No upper case" <<endl;
        }
        // Check if the digits are not used
        if(digit == false){
            cout << "・No digits" <<endl;
        }
        // Check if the special case is not used
        if(symbol == false){
            cout << "・No symbols" <<endl;
        }
        if (password_len < 15){
            cout << "・Password is recommended to be longer than 15 characters" <<endl;
        }
        cout << "\n" << endl;
    }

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
        cout << "invalid input.\n" << endl;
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
            cout << "invalid input.\n" << endl;
        }
    }while(input.empty() || input != "Y" && input != "y" && input != "N" && input != "n");

    return character_usage;
}

int main(){
    cout << "*****************************" << endl;
    cout << "*** Password Generator ***" << endl;
    cout << "*****************************\n" << endl;

    // Get user input for single/multi password generation option
    string generator_input;
    int generator_num = 0;
    // Repeat while the user input is empty or when value is not 1 or 2
     do{
        cout << "Choose the generating option by typing in the number: " << endl;
        cout << "1. Single generation" << "\n" << "2. Multiple generation" << endl;
        //Get user input and convert input to string
        auto [input, input_to_num] = input_to_int();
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
        auto [input, input_to_num] = input_to_int();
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
        if(ask_character_usage("Use lower case? (Y/N):") == true){
            characters += lower_case;
            characters_usage += 26;
        }
        // Ask if user wants to use upper case
        if(ask_character_usage("Use upper case? (Y/N):") == true){
            characters += upper_case;
            characters_usage += 26;
        }
        // Ask if user wants to use digits
        if(ask_character_usage("Use digits? (Y/N):") == true){
            characters += digits;
            characters_usage += 10;
        }
        // Ask if user wants to use special character
        if(ask_character_usage("Use symbols?(!@#$%^&*) (Y/N):") == true){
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
        check_entropy(characters_usage, lenght);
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
            if(passwords_num <= 0 || passwords_num > 10){
                cout << "invalid input.\n" << endl;
            }
        }while(passwords_input.empty() || (passwords_num <= 0 || passwords_num > 10) );

        // Generate multiple password
        vector<string> passwords = generate_multi_password(characters, lenght, engine, passwords_num);

        // Output password
        cout << "\n" << "==== Password generated!! ====\n" << endl;
        for(auto password : passwords){
            cout << password << "\n" << endl;
        }
        cout << "===============================\n" << endl;
        check_entropy(characters_usage, lenght);
        // Check the strength of the password and output string if there is any warning or caution
        for(auto password : passwords){
            check_strength(password);
        }
    }

    return 0;
}