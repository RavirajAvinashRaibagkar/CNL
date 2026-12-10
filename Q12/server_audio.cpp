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
    cout << "TCP Audio Server waiting on port 8080...\n";

    SOCKET clientSock = accept(serverSock, NULL, NULL);

    ofstream out("received_audio.mp3", ios::binary);
    char buf[4096];
    int n;
    while ((n = recv(clientSock, buf, sizeof(buf), 0)) > 0)
        out.write(buf, n);

    out.close();
    cout << "Audio file received and saved as received_audio.mp3\n";

    closesocket(clientSock);
    closesocket(serverSock);
    WSACleanup();
    return 0;
}

/*
THEORY:
Binary media files like audio (.mp3, .wav) contain raw binary bytes that must not
be altered by text-mode newline translation. Opening the file with ios::binary and
reading/writing via TCP recv()/send() ensures exact byte-for-byte audio transfer.
*/
