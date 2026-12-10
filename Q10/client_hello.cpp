#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(8080);

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    char msg[] = "Hello from Client!";
    send(sock, msg, sizeof(msg) - 1, 0);

    char buf[128] = {};
    int n = recv(sock, buf, sizeof(buf) - 1, 0);
    buf[n] = '\0';
    cout << "Server says: " << buf << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
The TCP client initiates a connection using connect() to the server's IP and port
(triggering the TCP 3-way handshake). It sends a "Hello" message with send(), waits
for the server's reply with recv(), and then closes the connection with closesocket().
*/
