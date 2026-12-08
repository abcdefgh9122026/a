#include <iostream>
#include <string>

using namespace std;

int main() {
    string b;
    cout << "Enter binary input: ";
    cin >> b;

    string top = "";
    string mid = "";
    string bottom = "";

    for (int i = 0; i < b.length(); i++) {

        bool high = (b[i] == '1');

        // Draw vertical transition
        if (i > 0 && b[i] != b[i - 1]) {
            top += "|";
            mid += "|";
            bottom += "|";
        }
        else {
            top += " ";
            mid += " ";
            bottom += " ";
        }

        if (high) {
            top += "__";
            mid += "  ";
            bottom += "  ";
        }
        else {
            top += "  ";
            mid += "  ";
            bottom += "__";
        }
    }

    cout << top << endl;
    cout << mid << endl;
    cout << bottom << endl;

    return 0;
}