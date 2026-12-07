#include "generator.h"
#include "string_handling.h"

using namespace std;

string Generator::generate_single_password(const string& characters, const int length) {
    string password;

    // Generate random string based on distribution
    // Add random string to "password" string to create configured length of password configured
    for (size_t i = 0; i < length; ++i) {
        password += characters[arc4random_uniform(characters.size())];
    }

    return password;
}

vector<string> Generator::generate_multi_password(const string& characters, const int length, const int passwords_num) {
    // Process random string to discrete uniform distribution
    string random_string;
    vector<string> passwords;
    
    // Generate random string based on number of password to generate
    for(size_t i = 0; i < passwords_num; i++) {
        // Generate random string based on distribution
        // Add random string to "password" string to create length of password configured
        for(size_t i = 0; i < length; ++i) {
            random_string += characters[arc4random_uniform(characters.size())];
        }
        // Add generated password to vector
        passwords.push_back(random_string);
        // Clear string for next loop
        random_string.clear();
    }

    return passwords;
}