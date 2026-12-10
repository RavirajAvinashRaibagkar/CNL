#include <iostream>
#include <sstream>
#include <string>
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
    cout << "TCP Arithmetic Calculator Server waiting on port 8080...\n";

    SOCKET clientSock = accept(serverSock, NULL, NULL);

    char buf[128] = {};
    int n = recv(clientSock, buf, sizeof(buf) - 1, 0);
    buf[n] = '\0';

    double a, b, res = 0;
    char op;
    stringstream ss(buf);
    ss >> a >> op >> b;

    if (op == '+') res = a + b;
    else if (op == '-') res = a - b;
    else if (op == '*') res = a * b;
    else if (op == '/') res = a / b;

    string reply = to_string(res);
    send(clientSock, reply.c_str(), reply.length(), 0);
    cout << "Computed " << a << " " << op << " " << b << " = " << res << endl;

    closesocket(clientSock);
    closesocket(serverSock);
    WSACleanup();
    return 0;
}

/*
THEORY:
A remote calculator follows the client-server RPC (Request-Response) model over TCP.
The client sends an arithmetic expression (operand1, operator, operand2), the server
parses and evaluates the expression, and sends the computed result back to the client.
*/
