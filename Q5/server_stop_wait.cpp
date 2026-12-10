#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in servAddr = {}, cliAddr = {};
    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = INADDR_ANY;
    servAddr.sin_port = htons(8080);

    bind(sock, (sockaddr*)&servAddr, sizeof(servAddr));
    cout << "One-Bit ARQ (Stop-and-Wait) Receiver waiting on port 8080...\n";

    int cliLen = sizeof(cliAddr);
    char buf[64];
    int expectedSeq = 0;

    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cliAddr, &cliLen);
        buf[n] = '\0';
        string msg(buf);

        if (msg == "END") {
            cout << "All frames received. Exiting.\n";
            break;
        }

        int seq = msg[0] - '0';
        cout << "\nReceived Frame with Seq " << seq << " (Expected: " << expectedSeq << ")";

        int choice;
        cout << "\nAccept frame? (1 = Send ACK, 0 = Simulate Error/NAK): ";
        cin >> choice;

        if (choice == 1) {
            if (seq == expectedSeq) {
                cout << "Accepted frame " << seq << endl;
                expectedSeq = 1 - expectedSeq;
            } else {
                cout << "Duplicate frame discarded!\n";
            }
            string ack = "ACK " + to_string(expectedSeq);
            sendto(sock, ack.c_str(), ack.length(), 0, (sockaddr*)&cliAddr, cliLen);
        } else {
            cout << "Sending NAK...\n";
            string nak = "NAK";
            sendto(sock, nak.c_str(), nak.length(), 0, (sockaddr*)&cliAddr, cliLen);
        }
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
One-Bit ARQ (Stop-and-Wait ARQ) is a sliding window protocol with window size 1
and 1-bit sequence numbers (0 and 1). The sender transmits one frame and waits for an
acknowledgement (ACK) before sending the next frame. If a frame is corrupted or lost
(simulated by NAK), the sender retransmits the same frame with the same sequence number.
*/
