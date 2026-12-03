# include "checker.h"

using namespace std;

void Checker::check_entropy(double character_usage, const int &length) {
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

void Checker::check_strength(const string &password) {
    // Check if each character type is used in the password
    bool lower = false;
    bool upper = false;
    bool digit = false;
    bool symbol = false;
    for(char c : password) {
        // Check if the char is lower case
        if(islower(c)) {
            lower = true;
        }
        // Check if the char is upper case
        if(isupper(c)) {
            upper = true;
        }
        // Check if the char is digit
        if(isdigit(c)) {
            digit = true;
        }
        // Check if the char is special character
        if(c == '!' || c == '@' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*') {
            symbol = true;
        }
    }

    int password_len = password.length();
    if(password_len < 15 || lower == false || upper == false || digit == false || symbol == false){
        cout << "Password " << "\"" << password << "\"" << " migth be easily predicted by following reason:" << endl;
        // Check if the lower case is not used
        if(lower == false) {
            cout << "・No lower case" <<endl;
        }
        // Check if the upper case is not used
        if(upper == false) {
            cout << "・No upper case" <<endl;
        }
        // Check if the digits are not used
        if(digit == false) {
            cout << "・No digits" <<endl;
        }
        // Check if the special case is not used
        if(symbol == false) {
            cout << "・No symbols" <<endl;
        }
        if (password_len < 15) {
            cout << "・Password is recommended to be longer than 15 characters" <<endl;
        }
        cout << "\n" << endl;
    }

    return;
}