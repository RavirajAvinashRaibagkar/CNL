#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in servAddr = {}, cliAddr = {};
    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = INADDR_ANY;
    servAddr.sin_port = htons(8080);

    bind(sock, (sockaddr*)&servAddr, sizeof(servAddr));
    cout << "UDP File Receiver waiting on port 8080...\n";

    int cliLen = sizeof(cliAddr);
    char buf[1025];

    int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cliAddr, &cliLen);
    buf[n] = '\0';
    string outName = string("recv_") + buf;

    ofstream out(outName, ios::binary);
    while (true) {
        n = recvfrom(sock, buf, sizeof(buf), 0, (sockaddr*)&cliAddr, &cliLen);
        if (buf[0] == 'E')
            break;
        out.write(buf + 1, n - 1);
    }

    out.close();
    cout << "File saved as " << outName << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
UDP (User Datagram Protocol) is a connectionless transport protocol using
socket(), bind(), recvfrom(), and sendto() primitives. For file transfer (Script,
Text, Audio, or Video), the receiver saves incoming datagrams in binary mode
(ios::binary) until an end-of-file ('E') datagram arrives.
*/
