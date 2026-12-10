#include <iostream>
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

    string func;
    double deg;
    cout << "Enter function (sin/cos/tan) and angle in degrees (e.g. sin 30): ";
    cin >> func >> deg;

    string req = func + " " + to_string(deg);
    send(sock, req.c_str(), req.length(), 0);

    char buf[128] = {};
    int n = recv(sock, buf, sizeof(buf) - 1, 0);
    buf[n] = '\0';
    cout << "Result from server: " << buf << endl;

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
THEORY:
The Trigonometry Calculator client sends a trigonometric operation and angle in
degrees over a TCP socket to the server and waits for the computed result, allowing
packet inspection of TCP request/response traffic in Wireshark.
*/
