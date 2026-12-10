#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;
int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in servAddr = {};
    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servAddr.sin_port = htons(8080);
    int servLen = sizeof(servAddr);
    string filename;
    cout << "Enter file to send (Script/Text/Audio/Video): ";
    cin >> filename;
    sendto(sock, filename.c_str(), filename.length(), 0, (sockaddr*)&servAddr, servLen);
    ifstream in(filename, ios::binary);
    char buf[1025];
    while (in.read(buf + 1, 1024) || in.gcount() > 0) {
        buf[0] = 'D';
        sendto(sock, buf, in.gcount() + 1, 0, (sockaddr*)&servAddr, servLen);
        Sleep(1);
    }
    buf[0] = 'E';
    sendto(sock, buf, 1, 0, (sockaddr*)&servAddr, servLen);
    in.close();
    cout << "File sent over UDP: " << filename << endl;
    closesocket(sock);
    WSACleanup();
    return 0;
}
