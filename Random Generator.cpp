#include <algorithm>
#include <cctype>
#include <iostream>
#include <random>
#include <string>

using namespace std;

int main(){
    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<int> dist_0_to_1(0, 1);
    uniform_int_distribution<int> dist_0_to_25(0, 25);
    uniform_int_distribution<int> dist_0_to_9(0, 9);
    uniform_int_distribution<int> dist_0_to_13(0, 13);
    uniform_int_distribution<int> dist_0_to_49(0, 49);

    char character[26] = {} , number[10] = {} , special[14] = {
    '!', '@', '#', '$', '%', '^', '&', '*',
    '(', ')', '-', '_', '=', '+'
    };

    for(int i = 0; i < 26; i++){
        character[i] = (char)('a' + i);
    }

    for(int i = 0 ; i <= 9; i++){
        number[i] = (char)('0' + i);
    }

    int passwordLength ; cin >> passwordLength;
    while(passwordLength < 4){
        cout << "The length is invalid \n";
        cin >> passwordLength;
    }
    
    string password; 

    password.push_back(number[dist_0_to_9(gen)]);
    password.push_back(character[dist_0_to_25(gen)]);
    password.push_back(static_cast<char>(toupper(static_cast<unsigned char>(character[dist_0_to_25(gen)]))));
    password.push_back(special[dist_0_to_13(gen)]);
    
    for(int i = 4 ; i < passwordLength; i++){
        int randomNum = dist_0_to_49(gen);

        if(randomNum <= 25){
            int upper = dist_0_to_1(gen);
            if(upper){
                password.push_back(static_cast<char>(toupper(static_cast<unsigned char>(character[randomNum]))));
            }else{
                password.push_back(character[randomNum]);
            }
        }else if(randomNum <= 35){
            password.push_back(number[randomNum - 26]);
        }else{
            password.push_back(special[randomNum - 36]);
        }
    }

    shuffle(password.begin(), password.end(), gen);
    cout << password ;

    return 0;
}