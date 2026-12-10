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

    char ch;
    cout << "Enter an ASCII character to send: ";
    cin >> ch;

    int h[12] = {};
    int dataPos[7] = {3, 5, 6, 7, 9, 10, 11};
    for (int i = 0; i < 7; i++)
        h[dataPos[i]] = ((int)ch >> i) & 1;

    h[1] = h[3] ^ h[5] ^ h[7] ^ h[9] ^ h[11];
    h[2] = h[3] ^ h[6] ^ h[7] ^ h[10] ^ h[11];
    h[4] = h[5] ^ h[6] ^ h[7];
    h[8] = h[9] ^ h[10] ^ h[11];

    cout << "Generated 11-bit Hamming code: ";
    for (int i = 1; i <= 11; i++) cout << h[i];
    cout << endl;

    int flipPos;
    cout << "Enter bit position (1-11) to flip for error test (0 for none): ";
    cin >> flipPos;
    if (flipPos >= 1 && flipPos <= 11)
        h[flipPos] ^= 1;

    char buf[12] = {};
    for (int i = 1; i <= 11; i++)
        buf[i - 1] = h[i] + '0';

    send(sock, buf, 11, 0);
    cout << "Sent frame: " << buf << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
The Hamming client converts a 7-bit ASCII character into an 11-bit Hamming codeword
using even parity at positions 1, 2, 4, and 8. An optional single-bit flip simulates
channel noise before sending the codeword over a TCP socket to the server, allowing
demonstration of single-bit error detection and correction and Wireshark packet capture.
*/
