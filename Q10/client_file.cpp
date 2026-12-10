#include <iostream>
#include <fstream>
#include <string>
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

    string filename;
    cout << "Enter file name to send: ";
    cin >> filename;

    ifstream in(filename, ios::binary);
    char buf[1024];
    while (in.read(buf, sizeof(buf)) || in.gcount() > 0)
        send(sock, buf, in.gcount(), 0);

    in.close();
    cout << "File sent successfully.\n";

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
The TCP file transfer client reads the source file in fixed-size chunks (1024 bytes)
and transmits each chunk over the connected TCP socket using send(). Closing the
socket signals end-of-file (FIN) to the server.
*/
