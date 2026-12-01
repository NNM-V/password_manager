#include <iostream>
#include <random>
#include <algorithm>
#include <vector>

using namespace std;

string generate_password(const string &characters, const int length, mt19937 engine){
    uniform_int_distribution<> dist(0, characters.size() - 1);
    string password;
    for (size_t i = 0; i < length; ++i) {
        password += characters[dist(engine)];
    }

    return password;
}

vector<string> generate_multi_password(const string &characters, const int length, mt19937 engine, const int passwords_num){
    uniform_int_distribution<> dist(0, characters.size() - 1);
    string random_string;
    vector<string> passwords;
    for(size_t i = 0; i < passwords_num; i++){
        for(size_t i = 0; i < length; ++i){
            random_string += characters[dist(engine)];
        }
        passwords.push_back(random_string);
        random_string.clear();
    }

    return passwords;
}

void check_strength(const string &password){
    bool lower = false;
    bool upper = false;
    bool digit = false;
    bool symbol = false;
    for(char c : password){
        if(islower(c)){
            lower = true;
        }
        if(isupper(c)){
            upper = true;
        }
        if(isdigit(c)){
            digit = true;
        }
        if(c == '!' || c == '@' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*'){
            symbol = true;
        }
    }

    string weakness_str;
    int weakness_num = 0;
    int password_len = password.length();
    if((password_len <= 15) || (lower == false || upper == false || digit == false || symbol == false)){
        if(lower == false){
            weakness_str += "・No lower case letters\n";
            weakness_num += 1;
        }
        if(upper == false){
            weakness_str += "・No upper case letters\n";
            weakness_num += 1;
        }
        if(digit == false){
            weakness_str += "・No digits\n";
            weakness_num += 1;
        }
        if(symbol == false){
            weakness_str += "・No symbols\n";
            weakness_num += 1;
        }
        if(password_len < 15){
            weakness_str += "・Password is recommended to be longer than 15 characters\n";
            weakness_num += 1;
        }

        if(weakness_num >= 3){
            cout << "** !!Warning!! ** The password " << "\"" << password << "\"" << " is too weak with the following reason:\n" << endl;
            cout << weakness_str << endl;
            cout << "Please change your password immediately\n" << endl;
        }else{
            cout << "** Caution ** The password is not strong enough with following reason:\n" << endl;
            cout << weakness_str << endl;
        }
    }else{
        return;
    }
}

pair<string, int> input_to_int(){
    string input;
    getline(cin, input);

    auto is_alpha = remove_if(input.begin(), input.end(), [](char c) {return isalpha(c);});
    input.erase(is_alpha, input.end());
    
    int num;
    try{
        num = stoi(input);
    }catch(...){
        num = 0;
        cout << "invalid input." << endl;
    }

    return {input, num};
}

bool ask_character_usage(const string &message){
    string input;
    bool character_usage = false;
    do{
        cout << message << endl;
        getline(cin, input);
        if(input == "Y" || input == "y"){
            character_usage = true;
            break;
        }else if(input == "N" || input == "n"){
            character_usage = false;
        }else{
            cout << "invalid input." << endl;
        }
    }while(input.empty() || input != "Y" && input != "y" && input != "N" && input != "n");

    return character_usage;
}

int main(){
    string generator_input;
    int generator_num = 0;
     do{
        cout << "Choose the generating option by typing in the number: " << endl;
        cout << "1. Single generation" << "\n" << "2. Multiple generation" << endl;
        auto [input, input_to_num] = input_to_int();
        generator_input = input;
        generator_num = input_to_num;
    }while(generator_input.empty() || generator_num == 0);

    if(generator_num == 1){
        cout << "1. Single generation" << endl;
    }else if(generator_num == 2){
        cout << "2. Multiple generation" << endl;
    }else{
        generator_num = 0;
        cout << "invalid input." << endl;
    }

    string len_input;
    int len = 0;
    do{
        cout << "Input the length of the password between 4-40: "<<endl;
        auto [input, input_to_num] = input_to_int();
        len_input = input;
        len = input_to_num;
    }while(len_input.empty() || (len < 4 || len > 40) );
    
    cout << "Length of password: " << len << endl;

    string characters;
    const string lower_case = "abcdefghijklmnopqrstuvwxyz";
    const string upper_case = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const string digits = "0123456789";
    const string special_char = "!@#$%^&*";
    while (true)
    {
        if(ask_character_usage("Use lower case? (Y/N):") == true){
            characters += lower_case;
        }

        if(ask_character_usage("Use upper case? (Y/N):") == true){
            characters += upper_case;
        }

        if(ask_character_usage("Use number? (Y/N):") == true){
            characters += digits;
        }

        if(ask_character_usage("Use special character? (Y/N):") == true){
            characters += special_char;
        }

        if(characters.empty()){
            cout << "Unable to generate password. Choose at least one character" << endl;
            characters.clear();
            continue;
        }else{
            break;
        }
    }

    random_device seed_gen;
    mt19937 engine(seed_gen());
    
    if(generator_num == 1){
        const string password = generate_password(characters, len, engine);
        cout << "\n" << "==== Password generated!! ====\n" << endl;
        cout << password << "\n" << endl;
        cout << "===============================\n" << endl;
        check_strength(password);
    }else if(generator_num == 2){
        string passwords_input;
        int passwords_num = 0;
        do{
            cout << "Input the number of passwords to generate between 1-10: "<<endl;
            auto [input, input_to_num] = input_to_int();
            passwords_input = input;
            passwords_num = input_to_num;
        }while(passwords_input.empty() || (passwords_num <= 0 || passwords_num > 10) );

        vector<string> passwords = generate_multi_password(characters, len, engine, passwords_num);
        cout << "\n" << "==== Password generated!! ====\n" << endl;
        for(auto password : passwords){
            cout << password << "\n" << endl;
        }
        cout << "===============================\n" << endl;
        for(auto password : passwords){
            check_strength(password);
        }
    }

    return 0;
}