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
    cout << "Selective Repeat Receiver waiting on port 8080...\n";

    int cliLen = sizeof(cliAddr);
    char buf[64];

    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cliAddr, &cliLen);
        buf[n] = '\0';
        int count = stoi(buf);
        if (count == -1) {
            cout << "All frames received. Exiting.\n";
            break;
        }

        cout << "\n--- Receiving " << count << " frame(s) ---\n";
        for (int i = 0; i < count; i++) {
            n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cliAddr, &cliLen);
            buf[n] = '\0';
            cout << "Received Frame " << buf << endl;
        }

        int lost;
        cout << "Enter lost frame number (-1 if all received OK): ";
        cin >> lost;

        if (lost != -1)
            cout << "Buffering other frames, requesting ONLY Frame " << lost << endl;

        string reply = to_string(lost);
        sendto(sock, reply.c_str(), reply.length(), 0, (sockaddr*)&cliAddr, cliLen);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
Selective Repeat ARQ improves efficiency over Go-Back-N by only retransmitting the
specific frame that was lost or corrupted. The receiver accepts and buffers valid
out-of-order frames within the window and sends a selective NAK only for the missing
frame, avoiding unnecessary retransmission of already received frames.
*/
