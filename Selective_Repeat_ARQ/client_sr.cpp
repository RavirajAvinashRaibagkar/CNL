#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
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
    int servLen = sizeof(servAddr);

    int total, win;
    cout << "Enter total frames: ";
    cin >> total;
    cout << "Enter window size: ";
    cin >> win;

    vector<bool> acked(total, false);
    int base = 0;
    char buf[64];

    while (base < total) {
        vector<int> toSend;
        for (int i = base; i < min(base + win, total); i++) {
            if (!acked[i])
                toSend.push_back(i);
        }

        string cntMsg = to_string(toSend.size());
        sendto(sock, cntMsg.c_str(), cntMsg.length(), 0, (sockaddr*)&servAddr, servLen);

        cout << "\nSending frames: ";
        for (int f : toSend) {
            cout << f << " ";
            string msg = to_string(f);
            sendto(sock, msg.c_str(), msg.length(), 0, (sockaddr*)&servAddr, servLen);
        }
        cout << endl;

        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&servAddr, &servLen);
        buf[n] = '\0';
        int lost = stoi(buf);

        for (int f : toSend) {
            if (f != lost)
                acked[f] = true;
        }
        if (lost != -1)
            cout << "NAK for Frame " << lost << " (will resend only Frame " << lost << ")\n";
        else
            cout << "All frames in batch ACKed!\n";

        while (base < total && acked[base])
            base++;
    }

    string endMsg = "-1";
    sendto(sock, endMsg.c_str(), endMsg.length(), 0, (sockaddr*)&servAddr, servLen);

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
In Selective Repeat ARQ, the sender tracks acknowledgements individually for each
frame in the window. If a frame is reported lost, all other frames in the batch are
marked acknowledged and only the lost frame is selectively retransmitted in the next
step, while the window slides past all consecutively acknowledged frames.
*/
