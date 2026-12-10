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
    cout << "TCP File Server listening on port 8080...\n";

    SOCKET clientSock = accept(serverSock, NULL, NULL);

    ofstream out("received_file.txt", ios::binary);
    char buf[1024];
    int n;
    while ((n = recv(clientSock, buf, sizeof(buf), 0)) > 0)
        out.write(buf, n);

    out.close();
    cout << "File saved as received_file.txt\n";

    closesocket(clientSock);
    closesocket(serverSock);
    WSACleanup();
    return 0;
}

/*
THEORY:
TCP guarantees ordered, lossless byte-stream delivery, making it ideal for file
transfer. The server accepts a TCP connection and repeatedly reads chunks using
recv() into a file until the client closes the connection (recv() returns 0).
*/
