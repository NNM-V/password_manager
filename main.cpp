#include <iostream>
#include <random>

using namespace std;

string generate_password(const string &characters, const int length, mt19937 engine){
    uniform_int_distribution<> dist(0, characters.size() - 1);
    string random_string;
    for (size_t i = 0; i < length; ++i) {
        random_string += characters[dist(engine)];
    }

    return random_string;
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
            cout << "** !!Warning!! ** The password is too weak with the following reason:\n" << endl;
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

string user_input(const string &message, const string &str){
    string characters;
    string input;
    do{
        cout << message << endl;
        getline(cin, input);
        if(input == "Y" || input == "y"){
            characters = str;
            break;
        }else if(input == "N" || input == "n"){
            break;
        }else{
            cout << "invalid input." << endl;
        }
    }while(input.empty() || input != "Y" && input != "y" && input != "N" && input != "n");

    return characters;
}

int main(){
    string len_input;
    int len = 0;
    do{
        cout << "Input the length of the password between 4-40: "<<endl;
        getline(cin, len_input);
        try{
            len = stoi(len_input);
            cout << "Length of password: " << len << endl;
        }catch(...){
            cout << "invalid input." << endl;
            len = 0;
        }
    }while(len_input.empty() || (len < 4 || len > 40) );
    
    string characters;
    while (true)
    {
        characters += user_input("Use lower case? (Y/N):", "abcdefghijklmnopqrstuvwxyz");
        characters += user_input("Use upper case? (Y/N):", "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
        characters += user_input("Use number? (Y/N):", "0123456789");
        characters += user_input("Use special character? (Y/N):", "!@#$%^&*");
        if(characters.empty()){
            cout << "Unable to generate password. Choose at least one character" << endl;
        }else{
            break;
        }
    }

    random_device seed_gen;
    mt19937 engine(seed_gen());
    const string password = generate_password(characters, len, engine);
    cout << "\n" << "==== Password generated!! ====\n" << endl;
    cout << password << "\n" << endl;
    cout << "===============================\n" << endl;
    check_strength(password);

    return 0;
}