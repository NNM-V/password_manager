#include "checker.h"
#include "string_handling.h"

#include <iostream>
#include <cmath>

using namespace std;

bool Checker::lower_usage(){
    for(char c : password_) {
        // Check if the char is lower case
        if(islower(c)) {
            lower_ = true;
        }
    }

    return false;
}

bool Checker::upper_usage(){
    for(char c : password_) {
        // Check if the char is upper case
        if(isupper(c)) {
            upper_ = true;
        }
    }

    return false;
}

bool Checker::digits_usage(){
    for(char c : password_) {
        // Check if the char is upper case
        if(isdigit(c)) {
            digits_ = true;
        }
    }

    return false;
}

bool Checker::symbols_usage(){
    for(char c : password_) {
        // Check if the char is upper case
        if(c == '!' || c == '@' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*') {
            symbols_ = true;
        }
    }

    return false;
}

int Checker::character_pattern(){
    // Check if each character type is used in the password
    int pattern = 0;
    // Check if the lower case is not used
    if(lower_ == true) {
        pattern += 26;
    }
    // Check if the upper case is not used
    if(upper_ == true) {
         pattern += 26;
    }
    // Check if the digits are not used
    if(digits_ == true) {
         pattern += 10;
    }
    // Check if the symbols are not used
    if(symbols_ == true) {
        pattern += 8;
    }

    return pattern;
}

double Checker::calculate_entropy(const int length){
    int pattern = character_pattern(); 
    double entropy = log2(pattern) * length;
    
    return entropy;
}

void Checker::check_entropy(const double entropy) {
    cout << "====== Password Strength ======" << endl;
    cout << '\n';
    if(entropy >= 100){
        cout << "Strength: Very strong" << endl;
        cout << "Entropy: " << entropy << " bit" << " (100 and up:Very strong 99-75:Strong 74-72:Weak 71-0:Very Weak)" <<endl;
    }else if(entropy >= 75){
        cout << "Strength: Strong" << endl;
        cout << "Entropy: " << entropy << " bit" << " (100 and up:Very strong 99-75:Strong 74-72:Weak 71-0:Very Weak)" <<endl;
    }else if(entropy >= 72){
        cout << "Strength: Weak" << endl;
        cout << "Entropy: " << entropy << " bit" << " (100 and up:Very strong 99-75:Strong 74-72:Weak 71-0:Very Weak)" <<endl;
        cout << '\n';
        cout << "The password is weak. Entropy is recommended to be higher than 75 bit." << endl;
    }else{
        cout << "Strength:Very Weak" << endl;
        cout << "Entropy: " << entropy << " bit" << " (100 and up:Very strong 99-75:Strong 74-72:Weak 71-0:Very Weak)" <<endl;
        cout << '\n';
        cout << "The password is too weak and predictable. Please change the password." << endl;
        cout << "Entropy is recommended to be higher than 75 bit." << endl;
    }
}

void Checker::check_strength() {
    int password_len = password_.length();

    cout << "\n" << endl;
    if(password_len < 15 || lower_ == false || upper_ == false || digits_ == false || symbols_ == false){
        cout << "Password " << "\"" << password_ << "\"" << " might be easily predicted by following reason:" << endl;
        // Check if the lower case is not used
        if(lower_ == false) {
            cout << "・No lower case" <<endl;
        }
        // Check if the upper case is not used
        if(upper_ == false) {
            cout << "・No upper case" <<endl;
        }
        // Check if the digits are not used
        if(digits_ == false) {
            cout << "・No digits" <<endl;
        }
        // Check if the symbols are not used
        if(symbols_ == false) {
            cout << "・No symbols" <<endl;
        }
        if (password_len < 15) {
            cout << "・Password is recommended to be longer than 15 characters" <<endl;
        }
    }

    return;
}