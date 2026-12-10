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

    double a, b;
    char op;
    cout << "Enter expression (e.g. 10 + 5): ";
    cin >> a >> op >> b;

    string req = to_string(a) + " " + op + " " + to_string(b);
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
The Arithmetic Calculator client accepts two numbers and an operator (+, -, *, /),
sends them as a string over a TCP socket to the server, and displays the evaluated
result returned by the server.
*/
