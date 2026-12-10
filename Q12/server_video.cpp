#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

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
    cout << "TCP Video Server waiting on port 8080...\n";

    SOCKET clientSock = accept(serverSock, NULL, NULL);

    ofstream out("received_video.mp4", ios::binary);
    char buf[4096];
    int n;
    while ((n = recv(clientSock, buf, sizeof(buf), 0)) > 0)
        out.write(buf, n);

    out.close();
    cout << "Video file received and saved as received_video.mp4\n";

    closesocket(clientSock);
    closesocket(serverSock);
    WSACleanup();
    return 0;
}

/*
THEORY:
Video files (.mp4, .avi) are large binary streams. Using TCP sockets with binary
file I/O guarantees that every byte arrives in sequence without corruption, making
the reconstructed video playable on the receiving peer.
*/
