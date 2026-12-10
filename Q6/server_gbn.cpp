#include <iostream>
#include <string>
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
    cout << "Go-Back-N Receiver waiting on port 8080...\n";

    int cliLen = sizeof(cliAddr);
    char buf[64];

    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cliAddr, &cliLen);
        buf[n] = '\0';
        int count = stoi(buf);
        if (count == -1) {
            cout << "Transmission complete.\n";
            break;
        }

        cout << "\n--- Receiving Window of " << count << " frames ---\n";
        int firstFrame = -1;
        for (int i = 0; i < count; i++) {
            n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cliAddr, &cliLen);
            buf[n] = '\0';
            int f = stoi(buf);
            if (i == 0) firstFrame = f;
            cout << "Received Frame " << f << endl;
        }

        int lost;
        cout << "Enter lost frame number (-1 if all received OK): ";
        cin >> lost;

        string reply;
        if (lost == -1) {
            reply = "ACK " + to_string(firstFrame + count);
        } else {
            cout << "Discarding frames from " << lost << " onwards!\n";
            reply = "NAK " + to_string(lost);
        }
        sendto(sock, reply.c_str(), reply.length(), 0, (sockaddr*)&cliAddr, cliLen);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
Go-Back-N ARQ allows the sender to transmit up to N frames (window size) without
waiting for individual ACKs. The receiver expects frames in strict order. If frame k
is lost or corrupted, the receiver discards frame k and all subsequent out-of-order
frames, requesting the sender to go back and retransmit starting from frame k.
*/
