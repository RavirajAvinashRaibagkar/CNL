#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in servAddr = {};
    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servAddr.sin_port = htons(8080);

    int total;
    cout << "Enter total number of frames to send: ";
    cin >> total;

    int seq = 0, i = 1;
    char buf[64];
    int servLen = sizeof(servAddr);

    while (i <= total) {
        string frame = to_string(seq) + ":Frame" + to_string(i);
        cout << "\nSending " << frame << "...\n";
        sendto(sock, frame.c_str(), frame.length(), 0, (sockaddr*)&servAddr, servLen);

        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&servAddr, &servLen);
        buf[n] = '\0';
        cout << "Receiver replied: " << buf << endl;

        if (string(buf).substr(0, 3) == "ACK") {
            seq = 1 - seq;
            i++;
        } else {
            cout << "Retransmitting Frame " << i << "...\n";
        }
    }

    string endMsg = "END";
    sendto(sock, endMsg.c_str(), endMsg.length(), 0, (sockaddr*)&servAddr, servLen);

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
In One-Bit ARQ (Stop-and-Wait), the sender alternates sequence numbers between 0 and 1.
After transmitting each frame over the socket, it stops and waits for an ACK from the
receiver. On receiving ACK, it flips the sequence number and sends the next frame; on
receiving NAK, it resends the current frame.
*/
