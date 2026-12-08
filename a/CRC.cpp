#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

string crc(string data, string divisor);
string polynomial(string expression);
string makePolynomial(string data, string divisor);

int main() {
    string input;
    string expression;
    string divisor;
    cout << "Enter a binary string: ";
    cin >> input;

    if (input.empty() || any_of(input.begin(), input.end(), [](char c){ return c != '0' && c != '1'; })) {
        cout << "Invalid input. Please enter a binary string." << endl;
        return 1;
    }

    cout << "Enter the polynomial (example x^4+x+1): ";
    cin >> expression;

    divisor = polynomial(expression);

    if (divisor.length() < 2 || divisor[0] != '1') {
        cout << "Invalid polynomial." << endl;
        return 1;
    }

    string remainder = crc(input, divisor);
    string transmitted = input + string(divisor.length() - 1, '0');
    for (int i = 0; i < remainder.length(); i++) {
        transmitted[transmitted.length() - remainder.length() + i] = remainder[i];
    }

    cout << "CRC: " << remainder << endl;
    cout << "Transmitted data: " << transmitted << endl;

    return 0;
}

string polynomial(string expression) {
    if (expression.empty()) {
        return "";
    }

    if (all_of(expression.begin(), expression.end(), [](char c){ return c == '0' || c == '1'; })) {
        return expression;
    }

    vector<string> terms;
    int start = 0;
    for (int i = 0; i <= expression.length(); i++) {
        if (i == expression.length() || expression[i] == '+') {
            terms.push_back(expression.substr(start, i - start));
            start = i + 1;
        }
    }

    vector<int> powers;
    int highestPower = 0;
    for (string term : terms) {
        int power;
        if (term == "1") {
            power = 0;
        } else if (term == "x") {
            power = 1;
        } else if (term.length() > 2 && term[0] == 'x' && term[1] == '^') {
            for (int i = 2; i < term.length(); i++) {
                if (term[i] < '0' || term[i] > '9') {
                    return "";
                }
            }
            power = stoi(term.substr(2));
        } else {
            return "";
        }

        powers.push_back(power);
        if (power > highestPower) {
            highestPower = power;
        }
    }

    vector<int> coefficients(highestPower + 1, 0);
    for (int power : powers) {
        coefficients[power] = 1 - coefficients[power];
    }

    string result;
    for (int i = highestPower; i >= 0; i--) {
        result += char(coefficients[i] + '0');
    }

    return result;
}

string makePolynomial(string data, string divisor) {
    return data + string(divisor.length() - 1, '0');
}

string crc(string data, string divisor) {
    string value = makePolynomial(data, divisor);

    for (int i = 0; i <= value.length() - divisor.length(); i++) {
        if (value[i] == '1') {
            for (int j = 0; j < divisor.length(); j++) {
                value[i + j] = (value[i + j] == divisor[j]) ? '0' : '1';
            }
        }
    }

    return value.substr(value.length() - divisor.length() + 1);
}