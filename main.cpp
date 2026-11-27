#include <iostream>
#include <random>

using namespace std;

string generate_string(int length){
    string characters = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!#$%&";;
   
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

int main(){
    int input=0;
    cout << "Input the length of the password between 1-100: "<<endl;
    while(!(cin>>input) || (input<0 || input>100)){
            cout<<"invalid input"<<endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    cout<<generate_string(input)<<endl;
    return 0;
}