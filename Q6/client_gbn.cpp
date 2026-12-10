#include <iostream>
#include <string>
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

    int base = 0;
    char buf[64];

    while (base < total) {
        int count = min(win, total - base);
        string cntMsg = to_string(count);
        sendto(sock, cntMsg.c_str(), cntMsg.length(), 0, (sockaddr*)&servAddr, servLen);

        cout << "\nSending window [" << base << " to " << base + count - 1 << "]:\n";
        for (int i = 0; i < count; i++) {
            string f = to_string(base + i);
            cout << "Sent Frame " << f << endl;
            sendto(sock, f.c_str(), f.length(), 0, (sockaddr*)&servAddr, servLen);
        }

        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&servAddr, &servLen);
        buf[n] = '\0';
        cout << "Receiver replied: " << buf << endl;

        string type = string(buf).substr(0, 3);
        int num = stoi(string(buf).substr(4));
        base = num; // for ACK num is next expected; for NAK num is lost frame
    }

    string endMsg = "-1";
    sendto(sock, endMsg.c_str(), endMsg.length(), 0, (sockaddr*)&servAddr, servLen);

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
In Go-Back-N protocol, the sender maintains a sliding window of size W and sends
up to W frames before waiting for acknowledgement. On receiving cumulative ACK k,
the window slides forward to k. On receiving NAK k, the sender resets its base to k
and retransmits frame k and all frames after it in the window.
*/
