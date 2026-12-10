#include <iostream>
#include <string>
#include <winsock2.h>
#include <windows.h>
using namespace std;

SOCKET sock;
sockaddr_in servAddr = {};

DWORD WINAPI recvThread(LPVOID lpParam) {
    char buf[256];
    sockaddr_in fromAddr;
    int fromLen = sizeof(fromAddr);
    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&fromAddr, &fromLen);
        if (n <= 0) continue;
        buf[n] = '\0';
        cout << "\nServer: " << buf << "\nYou: " << flush;
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in localAddr = {};
    localAddr.sin_family = AF_INET;
    localAddr.sin_addr.s_addr = INADDR_ANY;
    localAddr.sin_port = 0; // bind to any free local port
    bind(sock, (sockaddr*)&localAddr, sizeof(localAddr));

    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servAddr.sin_port = htons(8080);

    cout << "UDP Chat Client ready! Type a message (or 'exit' to quit).\n";
    CreateThread(NULL, 0, recvThread, NULL, 0, NULL);

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        sendto(sock, msg.c_str(), msg.length(), 0, (sockaddr*)&servAddr, sizeof(servAddr));
        if (msg == "exit") break;
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
The UDP chat client binds a local UDP socket so its background receiver thread
can immediately listen via recvfrom(), while the main thread sends datagrams to
the server via sendto(). Each message appears as an individual UDP datagram in Wireshark.
*/
