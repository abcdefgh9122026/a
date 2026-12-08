#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

string hammingCode(string word);

int main(){
    string word;
    cout << "Enter a binary string: ";
    cin >> word;

    if (word.empty() || any_of(word.begin(), word.end(), [](char c){ return c != '0' && c != '1'; })) {
        cout << "Invalid input. Please enter a binary string." << endl;
        return 1;
    }

    string encodedWord = hammingCode(word);
    cout << "Hamming code: " << encodedWord << endl;

    return 0;
}

string hammingCode(string word){
    string eword = "0000000";
    
    eword[0] = (((int)word[0] + (int)word[1]) + (int)word[2]) % 2 + '0';

}