#include <iostream>
#include <string>
using namespace std;

int main() {
    string bits;
    cout << "Enter binary data (e.g. 10110): ";
    cin >> bits;

    cout << "\nNRZ (Polar) : ";
    for (int i = 0; i < bits.length(); i++) {
        if (bits[i] == '1')
            cout << "+V ";
        else
            cout << "-V ";
    }

    cout << "\nNRZ-Inverted: ";
    int level = 1; // assume initial level +V
    for (int i = 0; i < bits.length(); i++) {
        if (bits[i] == '1')
            level = -level; // invert on 1
        cout << (level == 1 ? "+V " : "-V ");
    }

    cout << "\nBipolar AMI : ";
    int lastOne = -1; // next '1' starts with +V
    for (int i = 0; i < bits.length(); i++) {
        if (bits[i] == '0') {
            cout << "0  ";
        } else {
            lastOne = -lastOne;
            cout << (lastOne == 1 ? "+V " : "-V ");
        }
    }

    cout << endl;
    return 0;
}

/*
THEORY:
1. NRZ (Non-Return-to-Zero): Signal level stays constant during the bit interval
   (+V for 1 and -V for 0) without returning to zero.
2. NRZ-I (NRZ Inverted): Bit '1' causes a transition (inversion) in voltage level,
   while bit '0' causes no transition. It helps preserve synchronization on 1s.
3. Bipolar AMI (Alternate Mark Inversion): Uses three voltage levels (+V, 0, -V).
   Bit '0' is represented by 0 voltage, and bit '1' alternates between +V and -V.
   This eliminates the DC component completely.
*/
