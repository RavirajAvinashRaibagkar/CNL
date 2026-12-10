#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

string getRemainder(string data, string gen) {
    int n = gen.length();
    for (int i = 0; i <= (int)data.length() - n; i++) {
        if (data[i] == '1') {
            for (int j = 0; j < n; j++)
                data[i + j] = (data[i + j] == gen[j]) ? '0' : '1';
        }
    }
    return data.substr(data.length() - (n - 1));
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(8080);

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    string data, gen;
    cout << "Enter binary data (e.g. 100100): ";
    cin >> data;
    cout << "Enter generator (e.g. 1101): ";
    cin >> gen;

    string padded = data + string(gen.length() - 1, '0');
    string crc = getRemainder(padded, gen);
    string frame = data + crc;

    cout << "CRC Remainder     : " << crc << endl;
    cout << "Transmitted Frame : " << frame << endl;

    int pos;
    cout << "Enter bit position (1-" << frame.length() << ") to flip (0 for none): ";
    cin >> pos;
    if (pos >= 1 && pos <= (int)frame.length())
        frame[pos - 1] = (frame[pos - 1] == '0') ? '1' : '0';

    string msg = frame + " " + gen;
    send(sock, msg.c_str(), msg.length(), 0);
    cout << "Sent to server: " << frame << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
The CRC client appends (generator_length - 1) zeros to the message bits and computes
the XOR modulo-2 remainder. That remainder is appended to the original data to form
the codeword. An optional bit flip simulates channel noise before transmitting the
codeword and generator over TCP sockets for verification by the server.
*/
