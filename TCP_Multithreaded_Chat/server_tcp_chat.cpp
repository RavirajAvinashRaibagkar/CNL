#include <iostream>
#include <string>
#include <winsock2.h>
#include <windows.h>
using namespace std;
SOCKET clientSock;
DWORD WINAPI recvThread(LPVOID lpParam) {
    char buf[256];
    while (true) {
        int n = recv(clientSock, buf, sizeof(buf) - 1, 0);
        if (n <= 0) break;
        buf[n] = '\0';
        cout << "\nClient: " << buf << "\nYou: " << flush;
    }
    return 0;
}
int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    SOCKET serverSock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);
    bind(serverSock, (sockaddr*)&addr, sizeof(addr));
    listen(serverSock, 1);
    cout << "TCP Chat Server waiting on port 8080...\n";
    clientSock = accept(serverSock, NULL, NULL);
    cout << "Client connected! Start chatting (type 'exit' to quit).\n";
    CreateThread(NULL, 0, recvThread, NULL, 0, NULL);
    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        send(clientSock, msg.c_str(), msg.length(), 0);
        if (msg == "exit") break;
    }
    closesocket(clientSock);
    closesocket(serverSock);
    WSACleanup();
    return 0;
}
