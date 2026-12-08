#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int ROWS = 5;   // rows of the ASCII waveform grid
const int CELL = 4;   // width of a single bit cell (must be even, needed for mid-bit transitions)

// Canvas draws a signal on a small text grid:
//   row 0 -> +V level
//   row 2 -> 0V baseline
//   row 4 -> -V level
//   rows 1 and 3 hold the vertical '|' strokes that connect levels
struct Canvas {
    vector<string> g;
    int cols;

    Canvas(int bits) {
        cols = bits * CELL + 1;
        g.assign(ROWS, string(cols, ' '));
        for (int i = 0; i < cols; i++) g[2][i] = '-';   // baseline reference
    }

    // draw a full bit-cell as a flat line at the given row
    void h(int row, int bit) {
        int x = bit * CELL;
        for (int i = 0; i < CELL; i++) g[row][x + i] = '_';
    }

    // draw a half bit-cell (half = 0 for first half, 1 for second half)
    void half(int row, int bit, int halfIdx) {
        int x = bit * CELL + halfIdx * (CELL / 2);
        for (int i = 0; i < CELL / 2; i++) g[row][x + i] = '_';
    }

    // vertical connector at an arbitrary offset inside a bit cell (0..CELL)
    void vAt(int bit, int offset) {
        int x = bit * CELL + offset;
        g[1][x] = '|';
        g[2][x] = '+';
        g[3][x] = '|';
    }

    // vertical connector at the start of a bit cell
    void v(int bit) { vAt(bit, 0); }

    void print() {
        cout << " +V " << g[0] << "\n";
        cout << "    " << g[1] << "\n";
        cout << " 0V " << g[2] << "\n";
        cout << "    " << g[3] << "\n";
        cout << " -V " << g[4] << "\n";
    }
};

// ---------- validation ----------
bool isValidBitString(const string &s) {
    if (s.empty()) return false;
    for (char c : s) if (c != '0' && c != '1') return false;
    return true;
}

// ---------- encoders ----------

void unipolar(const string &b) {
    // 1 -> +V pulse, 0 -> 0V (rests on baseline, already drawn)
    Canvas c(b.size());
    for (size_t i = 0; i < b.size(); i++)
        if (b[i] == '1') c.h(0, i);
    c.print();
}

void polar(const string &b) {
    // 1 -> +V, 0 -> -V, vertical drawn whenever level changes
    Canvas c(b.size());
    bool prev = b[0] == '1';
    c.h(prev ? 0 : 4, 0);
    for (size_t i = 1; i < b.size(); i++) {
        bool cur = b[i] == '1';
        if (cur != prev) c.v(i);
        c.h(cur ? 0 : 4, i);
        prev = cur;
    }
    c.print();
}

void nrzi(const string &b) {
    // 1 -> transition (level flips), 0 -> no transition (level stays)
    // starting level is assumed LOW; this is a convention, not a rule
    Canvas c(b.size());
    bool high = false;
    for (size_t i = 0; i < b.size(); i++) {
        bool before = high;
        if (b[i] == '1') high = !high;
        if (i > 0 && high != before) c.v(i);
        c.h(high ? 0 : 4, i);
    }
    c.print();
}

void ami(const string &b) {
    // 0 -> 0V, successive 1s alternate polarity (+V/-V)
    Canvas c(b.size());
    bool nextPos = true;
    bool havePrevPulse = false;
    bool prevPos = false;
    for (size_t i = 0; i < b.size(); i++) {
        if (b[i] == '1') {
            bool curPos = nextPos;
            c.h(curPos ? 0 : 4, i);
            if (havePrevPulse && curPos != prevPos) c.v(i);
            prevPos = curPos;
            nextPos = !nextPos;
            havePrevPulse = true;
        }
        // '0' bits stay on the baseline, which is already drawn
    }
    c.print();
}

void manchester(const string &b) {
    // G.E. Thomas convention: 1 = low->high transition at mid-bit, 0 = high->low
    Canvas c(b.size());
    for (size_t i = 0; i < b.size(); i++) {
        bool one = b[i] == '1';
        int firstRow  = one ? 4 : 0;   // start low for '1', start high for '0'
        int secondRow = one ? 0 : 4;

        // boundary transition if the level jumps from the previous bit's end
        if (i > 0) {
            bool prevOne = b[i - 1] == '1';
            int prevSecondRow = prevOne ? 0 : 4;
            if (prevSecondRow != firstRow) c.vAt(i, 0);
        }

        c.half(firstRow, i, 0);
        c.vAt(i, CELL / 2);       // guaranteed mid-bit transition
        c.half(secondRow, i, 1);
    }
    cout << "\nManchester Encoding  (1 = L->H at mid-bit, 0 = H->L at mid-bit)\n";
    c.print();
}

void diffManchester(const string &b) {
    // always a transition at mid-bit; a '0' adds an extra transition at the
    // start of the bit, a '1' has no transition at the start
    Canvas c(b.size());
    bool high = true; // arbitrary starting level
    for (size_t i = 0; i < b.size(); i++) {
        if (b[i] == '0') {
            high = !high;
            if (i > 0) c.vAt(i, 0);
        }
        int firstRow = high ? 0 : 4;
        c.half(firstRow, i, 0);

        c.vAt(i, CELL / 2);       // guaranteed mid-bit transition
        high = !high;
        int secondRow = high ? 0 : 4;
        c.half(secondRow, i, 1);
    }
    cout << "\nDifferential Manchester  (transition always at mid-bit; extra transition at start = '0')\n";
    c.print();
}

int main() {
    string bits;
    do {
        cout << "Enter binary string (only 0s and 1s): ";
        cin >> bits;
        if (!isValidBitString(bits))
            cout << "Invalid input, please enter a non-empty string of 0s and 1s.\n";
    } while (!isValidBitString(bits));

    int ch;
    do {
        cout << "\n====== MENU ======\n";
        cout << "1. Unipolar NRZ\n";
        cout << "2. Polar NRZ\n";
        cout << "3. NRZ-I\n";
        cout << "4. Bipolar AMI\n";
        cout << "5. Manchester\n";
        cout << "6. Differential Manchester\n";
        cout << "7. Enter a new bit string\n";
        cout << "0. Exit\nChoice: ";
        cin >> ch;

        switch (ch) {
            case 1: cout << "\nUnipolar NRZ\n"; unipolar(bits); break;
            case 2: cout << "\nPolar NRZ\n"; polar(bits); break;
            case 3: cout << "\nNRZ-I\n"; nrzi(bits); break;
            case 4: cout << "\nBipolar AMI\n"; ami(bits); break;
            case 5: manchester(bits); break;
            case 6: diffManchester(bits); break;
            case 7:
                do {
                    cout << "Enter binary string (only 0s and 1s): ";
                    cin >> bits;
                    if (!isValidBitString(bits))
                        cout << "Invalid input, please enter a non-empty string of 0s and 1s.\n";
                } while (!isValidBitString(bits));
                break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice, try again.\n"; break;
        }
    } while (ch);

    return 0;
}