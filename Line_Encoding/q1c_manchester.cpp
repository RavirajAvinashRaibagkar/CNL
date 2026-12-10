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
            cout << "+V,-V | "; // High to Low
        else
            cout << "-V,+V | "; // Low to High
    }

    cout << "\nDifferential Manchester: ";
    int prev = 1; // assume previous second-half level was +V
    for (int i = 0; i < bits.length(); i++) {
        if (bits[i] == '0')
            prev = -prev; // transition at start for 0
        int firstHalf = prev;
        int secondHalf = -prev; // always transition in the middle
        prev = secondHalf;

        cout << (firstHalf == 1 ? "+V," : "-V,")
             << (secondHalf == 1 ? "+V | " : "-V | ");
    }

    cout << endl;
    return 0;
}

/*
THEORY:
1. Manchester Encoding: Combines clock and data into a single self-synchronizing
   signal by always having a transition in the middle of each bit interval.
   In IEEE 802.3, '0' is High-to-Low (+V,-V) and '1' is Low-to-High (-V,+V).
2. Differential Manchester: Always has a mid-bit transition for clocking, while
   data is encoded by the presence or absence of a transition at the start of the bit:
   '0' has a transition at the start, and '1' has no transition at the start.
*/
