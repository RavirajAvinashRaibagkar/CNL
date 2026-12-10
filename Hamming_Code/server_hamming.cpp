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
    cout << "Hamming Server waiting on port 8080...\n";
    SOCKET clientSock = accept(serverSock, NULL, NULL);
    char buf[32] = {};
    recv(clientSock, buf, 11, 0);
    cout << "Received 11-bit Hamming code: " << buf << endl;
    int h[12];
    for (int i = 1; i <= 11; i++)
        h[i] = buf[i - 1] - '0';
    int c1 = h[1] ^ h[3] ^ h[5] ^ h[7] ^ h[9] ^ h[11];
    int c2 = h[2] ^ h[3] ^ h[6] ^ h[7] ^ h[10] ^ h[11];
    int c4 = h[4] ^ h[5] ^ h[6] ^ h[7];
    int c8 = h[8] ^ h[9] ^ h[10] ^ h[11];
    int errPos = c1 * 1 + c2 * 2 + c4 * 4 + c8 * 8;
    if (errPos == 0) {
        cout << "No error detected!\n";
    } else {
        cout << "Error detected at bit position: " << errPos << endl;
        h[errPos] ^= 1;
        cout << "Corrected Hamming code: ";
        for (int i = 1; i <= 11; i++) cout << h[i];
        cout << endl;
    }
    int dataPos[7] = {3, 5, 6, 7, 9, 10, 11};
    int ascii = 0;
    for (int i = 0; i < 7; i++)
        ascii |= (h[dataPos[i]] << i);
    cout << "Decoded ASCII character: " << (char)ascii << " (ASCII " << ascii << ")\n";
    closesocket(clientSock);
    closesocket(serverSock);
    WSACleanup();
    return 0;
}
