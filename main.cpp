#include <iostream>
#include <random>

using namespace std;

string generate_string(const string &characters, const int length){
    random_device seed_gen;
    uint32_t seed = seed_gen();
    mt19937 engine(seed);
    uniform_int_distribution<> dist(0, characters.size()-1);

    string random_string;
    for (size_t i = 0; i < length; ++i) {
        random_string += characters[dist(engine)];
    }

    return random_string;
}

void password_strength(const string &password){
    string warning_str = "** Warning ** Password is not strong enough with following reason:\n";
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

    if(lower == false){
        warning_str += "No lower case letters\n";
    }
    if(upper == false){
        warning_str += "No upper case letters\n";
    }
    if(digit == false){
        warning_str += "No digits\n";
    }
    if(symbol == false){
        warning_str += "No symbols";
    }

    cout<<warning_str<<endl;
}

string user_input(const string &message, const string &str){
    string characters;
    string input;
    do{
        cout<<message<<endl;
        getline(cin, input);
        if(input == "Y" || input == "y"){
            characters = str;
            break;
        }else if(input == "N" || input == "n"){
            break;
        }else{
            cout<<"invalid input."<<endl;
        }
    }while(input.empty() || input != "Y" && input != "y" && input != "N" && input != "n");

    return characters;
}

int main(){
    string len_input;
    int len = 0;
    do{
        cout << "Input the length of the password between 1-99: "<<endl;
        getline(cin, len_input);
        try{
            len = stoi(len_input);
            cout<<"Length of password: "<<len<<endl;
        }catch(...){
            cout<<"invalid input."<<endl;
            len = 0;
        }
    }while(len_input.empty() || (len <= 0 || len > 99) );
    
    string characters;
    while (true)
    {
        characters += user_input("Use lower case? (Y/N):", "abcdefghijklmnopqrstuvwxyz");
        characters += user_input("Use upper case? (Y/N):", "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
        characters += user_input("Use number? (Y/N):", "0123456789");
        characters += user_input("Use special character? (Y/N):", "!@#$%^&*");
        if(characters.empty()){
            cout<<"Unable to generate password. Choose at least one character"<<endl;
        }else{
            break;
        }
    }

    const string password = generate_string(characters, len);
    cout<<password<<endl;
    password_strength(password);

    return 0;
}