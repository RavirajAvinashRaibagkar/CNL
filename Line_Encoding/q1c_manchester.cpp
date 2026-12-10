#include <iostream>
#include <string>
using namespace std;
int main() {
    string bits;
    cout << "Enter binary data (e.g. 10110): ";
    cin >> bits;
    cout << "\nManchester (IEEE 802.3): ";
    for (int i = 0; i < bits.length(); i++) {
        if (bits[i] == '0')
            cout << "+V,-V | ";
        else
            cout << "-V,+V | ";
    }
    cout << "\nDifferential Manchester: ";
    int prev = 1;
    for (int i = 0; i < bits.length(); i++) {
        if (bits[i] == '0')
            prev = -prev;
        int firstHalf = prev;
        int secondHalf = -prev;
        prev = secondHalf;
        cout << (firstHalf == 1 ? "+V," : "-V,")
             << (secondHalf == 1 ? "+V | " : "-V | ");
    }
    cout << endl;
    return 0;
}
