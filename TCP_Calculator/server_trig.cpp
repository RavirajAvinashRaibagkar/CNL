#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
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
    cout << "TCP Trigonometry Calculator Server waiting on port 8080...\n";

    SOCKET clientSock = accept(serverSock, NULL, NULL);

    char buf[128] = {};
    int n = recv(clientSock, buf, sizeof(buf) - 1, 0);
    buf[n] = '\0';

    string func;
    double deg, res = 0;
    stringstream ss(buf);
    ss >> func >> deg;

    double rad = deg * 3.14159265 / 180.0;
    if (func == "sin") res = sin(rad);
    else if (func == "cos") res = cos(rad);
    else if (func == "tan") res = tan(rad);

    string reply = to_string(res);
    send(clientSock, reply.c_str(), reply.length(), 0);
    cout << "Computed " << func << "(" << deg << " deg) = " << res << endl;

    closesocket(clientSock);
    closesocket(serverSock);
    WSACleanup();
    return 0;
}

/*
THEORY:
The Trigonometry Calculator server receives a function name (sin, cos, tan) and an
angle in degrees over TCP, converts degrees to radians (deg * pi / 180), computes
the trigonometric value using <cmath>, and sends the result back to the client.
*/
