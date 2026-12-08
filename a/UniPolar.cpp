#include<iostream>

using namespace std;

int main() {
    string b;

    cout << "Enter a input : ";
    cin >> b;
    cout << "|";
    for(int i = 0; i < b.length(); i++) {
        if(b[i] == '0'){
            cout << "  ";
        }
        else if(b[i] == '1'){
            cout << "_ ";
        }
    }

    cout << endl;
    cout << "|";
    cout << "_";
    for(int i = 1; i < b.length(); i++) {
        if(b[i] != b[i-1]){
            cout << "|_";
        }
        else{
            cout << " _";
        }
    }
    cout << endl;
    cout << "|";

    return 0;
}