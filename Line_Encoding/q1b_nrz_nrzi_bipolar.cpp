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
    int level = 1;
    for (int i = 0; i < bits.length(); i++) {
        if (bits[i] == '1')
            level = -level;
        cout << (level == 1 ? "+V " : "-V ");
    }
    cout << "\nBipolar AMI : ";
    int lastOne = -1;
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
