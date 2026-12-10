#include <iostream>
#include <string>
#include <winsock2.h>
#include <windows.h>
using namespace std;

SOCKET sock;

DWORD WINAPI recvThread(LPVOID lpParam) {
    char buf[256];
    while (true) {
        int n = recv(sock, buf, sizeof(buf) - 1, 0);
        if (n <= 0) break;
        buf[n] = '\0';
        cout << "\nServer: " << buf << "\nYou: " << flush;
    }
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(8080);

    connect(sock, (sockaddr*)&addr, sizeof(addr));
    cout << "Connected to TCP Chat Server! Start chatting (type 'exit' to quit).\n";

    CreateThread(NULL, 0, recvThread, NULL, 0, NULL);

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        send(sock, msg.c_str(), msg.length(), 0);
        if (msg == "exit") break;
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
The TCP chat client uses two concurrent execution threads: a background thread
created with CreateThread() to receive messages from the server via recv(), and
the main thread to send typed messages via send() independently without blocking.
*/
