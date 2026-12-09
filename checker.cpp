#include "checker.h"
#include "string_handling.h"

#include <iostream>
#include <cmath>

using namespace std;

bool Checker::lower_usage(){
    // Check if each character type is used in the password
    bool lower = false;
    for(char c : password_) {
        // Check if the char is lower case
        if(islower(c)) {
            lower = true;
        }
    }

    return lower;
}

bool Checker::upper_usage(){
    bool upper = false;
    for(char c : password_) {
        // Check if the char is upper case
        if(isupper(c)) {
            upper = true;
        }
    }

    return upper;
}

bool Checker::digits_usage(){
    bool digits = false;
    for(char c : password_) {
        // Check if the char is upper case
        if(isdigit(c)) {
            digits = true;
        }
    }

    return digits;
}

bool Checker::symbols_usage(){
     bool symbols = false;
    for(char c : password_) {
        // Check if the char is upper case
        if(c == '!' || c == '@' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*') {
            symbols = true;
        }
    }

    return symbols;
}

int Checker::character_pattern(){
    // Check if each character type is used in the password
    int pattern = 0;
    bool lower = lower_usage();
    bool upper = upper_usage();
    bool digit = digits_usage();
    bool symbol = symbols_usage();

    // Check if the lower case is not used
    if(lower == true) {
        pattern += 26;
    }
    // Check if the upper case is not used
    if(upper == true) {
         pattern += 26;
    }
    // Check if the digits are not used
    if(digit == true) {
         pattern += 10;
    }
    // Check if the symbols are not used
    if(symbol == true) {
        pattern += 8;
    }
    
    return pattern;
}

double Checker::calculate_entropy(const int& length){
    int pattern = character_pattern(); 
    double entropy = log2(pattern) * length;
    
    return entropy;
}

void Checker::check_entropy() {
    int entropy = calculate_entropy(password_.length());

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

void Checker::check_strength() {
    // Check if each character type is used in the password
    bool lower = lower_usage();
    bool upper = upper_usage();
    bool digit = digits_usage();
    bool symbol = symbols_usage();

    int password_len = password_.length();
    if(password_len < 15 || lower == false || upper == false || digit == false || symbol == false){
        cout << "Password " << "\"" << password_ << "\"" << " might be easily predicted by following reason:" << endl;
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
        // Check if the symbols are not used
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