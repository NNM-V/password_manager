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
    string test = "ABCdef123";
    string warning_str = "** Warning ** Password is not strong enough with following reason:\n";
    bool lower = false;
    bool upper = false;
    bool digit = false;
    bool symbol = false;
    for(char c : test){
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

    string lower_input;
    const string lower_str = "abcdefghijklmnopqrstuvwxyz";
    do{
        cout<<"Use lower case?:"<<endl;
        getline(cin, lower_input);
        if(lower_input == "Y" || lower_input == "y"){
            characters += lower_str;
            break;
        }else if(lower_input == "N" || lower_input == "n"){
            break;
        }
    }while(lower_input.empty());

    string upper_input;
    const string upper_str = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
     do{
        cout<<"Use upper case?:"<<endl;
        getline(cin, upper_input);
        if(upper_input == "Y" || upper_input == "y"){
            characters += upper_str;
            break;
        }else if(upper_input == "N" || upper_input == "n"){
            break;
        }
    }while(upper_input.empty());


    string num_input;
    const string num_str = "0123456789";
     do{
        cout<<"Use number?:"<<endl;
        getline(cin, num_input);
        if(num_input == "Y" || num_input == "y"){
            characters += num_str;
            break;
        }else if(num_input == "N" || num_input == "n"){
            break;
        }
    }while(num_input.empty());

    string special_input;
    const string special_str = "!@#$%^&*";
    do{
        cout<<"Use special character?:"<<endl;
        getline(cin, special_input);
        if(special_input == "Y" || special_input == "y"){
            characters += special_str;
            break;
        }else if(special_input == "N" || special_input == "n"){
            break;
        }
    }while(special_input.empty());

    const string password = generate_string(characters, len);
    cout<<password<<endl;
    password_strength(password);

    return 0;
}