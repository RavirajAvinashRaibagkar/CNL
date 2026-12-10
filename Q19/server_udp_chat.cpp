#include <iostream>
#include <string>
#include <winsock2.h>
#include <windows.h>
using namespace std;

SOCKET sock;
sockaddr_in cliAddr = {};
int cliLen = sizeof(cliAddr);
bool hasClient = false;

DWORD WINAPI recvThread(LPVOID lpParam) {
    char buf[256];
    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cliAddr, &cliLen);
        if (n <= 0) continue;
        hasClient = true;
        buf[n] = '\0';
        cout << "\nClient: " << buf << "\nYou: " << flush;
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in servAddr = {};
    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = INADDR_ANY;
    servAddr.sin_port = htons(8080);

    bind(sock, (sockaddr*)&servAddr, sizeof(servAddr));
    cout << "UDP Chat Server listening on port 8080...\n";

    CreateThread(NULL, 0, recvThread, NULL, 0, NULL);

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        if (hasClient)
            sendto(sock, msg.c_str(), msg.length(), 0, (sockaddr*)&cliAddr, cliLen);
        if (msg == "exit") break;
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
Multithreaded UDP chat provides asynchronous peer-to-peer messaging over connectionless
datagrams. One thread uses recvfrom() to capture incoming datagrams and learn the
peer's address, while the main thread uses sendto() to transmit chat messages concurrently.
*/
