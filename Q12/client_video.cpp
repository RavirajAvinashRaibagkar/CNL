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
    cout << "Enter video file name (e.g. clip.mp4): ";
    cin >> filename;

    ifstream in(filename, ios::binary);
    char buf[4096];
    while (in.read(buf, sizeof(buf)) || in.gcount() > 0)
        send(sock, buf, in.gcount(), 0);

    in.close();
    cout << "Video file sent successfully.\n";

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
The TCP video client reads the video file in 4 KB binary blocks and sends them
over the established TCP stream. Wireshark captures multiple TCP segments carrying
the video payload followed by a FIN packet when the socket closes.
*/
