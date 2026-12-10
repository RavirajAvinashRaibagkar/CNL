#include <iostream>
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
    cout << "TCP Hello Server listening on port 8080...\n";

    SOCKET clientSock = accept(serverSock, NULL, NULL);

    char buf[128] = {};
    int n = recv(clientSock, buf, sizeof(buf) - 1, 0);
    buf[n] = '\0';
    cout << "Client says: " << buf << endl;

    char reply[] = "Hello from Server!";
    send(clientSock, reply, sizeof(reply) - 1, 0);
    cout << "Sent reply to Client.\n";

    closesocket(clientSock);
    closesocket(serverSock);
    WSACleanup();
    return 0;
}

/*
THEORY:
TCP (Transmission Control Protocol) is a connection-oriented, reliable transport
protocol using Berkeley socket primitives: socket(), bind(), listen(), accept() on
the server, and socket(), connect() on the client. After the 3-way handshake,
both peers exchange messages reliably using send() and recv().
*/
