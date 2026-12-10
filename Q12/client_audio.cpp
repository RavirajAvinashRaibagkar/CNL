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
    cout << "Enter audio file name (e.g. song.mp3): ";
    cin >> filename;

    ifstream in(filename, ios::binary);
    char buf[4096];
    while (in.read(buf, sizeof(buf)) || in.gcount() > 0)
        send(sock, buf, in.gcount(), 0);

    in.close();
    cout << "Audio file sent successfully.\n";

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
The TCP audio client opens the audio file in binary mode (ios::binary) and streams
it in 4 KB buffers over TCP. TCP segmentation and flow control automatically handle
large media transfers reliably across the network.
*/
