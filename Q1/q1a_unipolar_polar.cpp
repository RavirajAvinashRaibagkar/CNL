#include <iostream>
#include <string>
using namespace std;

int main() {
    string bits;
    cout << "Enter binary data (e.g. 10110): ";
    cin >> bits;

    cout << "\nUnipolar NRZ: ";
    for (int i = 0; i < bits.length(); i++) {
        if (bits[i] == '1')
            cout << "+V ";
        else
            cout << "0  ";
    }

    cout << "\nPolar NRZ-L : ";
    for (int i = 0; i < bits.length(); i++) {
        if (bits[i] == '1')
            cout << "+V ";
        else
            cout << "-V ";
    }

    cout << "\nPolar RZ    : ";
    for (int i = 0; i < bits.length(); i++) {
        if (bits[i] == '1')
            cout << "+V,0 ";
        else
            cout << "-V,0 ";
    }

    cout << endl;
    return 0;
}

/*
THEORY:
Line coding converts digital binary data (0s and 1s) into digital signals for transmission.
1. Unipolar NRZ: Uses only one voltage polarity (+V for 1 and 0 for 0). It is simple
   but suffers from DC component and synchronization issues on long strings of 0s or 1s.
2. Polar NRZ-L: Uses two voltage levels (+V for 1 and -V for 0). It reduces the DC
   component compared to unipolar encoding.
3. Polar RZ (Return-to-Zero): Uses three levels (+V, 0, -V). Each bit transitions
   to 0 in the middle of the bit period, providing better clock synchronization.
*/
