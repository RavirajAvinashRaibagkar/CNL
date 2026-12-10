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
