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
    SOCKET serverSock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);
    bind(serverSock, (sockaddr*)&addr, sizeof(addr));
    listen(serverSock, 1);
    cout << "CRC Server waiting on port 8080...\n";
    SOCKET clientSock = accept(serverSock, NULL, NULL);
    char buf[256] = {};
    int bytes = recv(clientSock, buf, sizeof(buf) - 1, 0);
    buf[bytes] = '\0';
    string msg(buf);
    int sp = msg.find(' ');
    string frame = msg.substr(0, sp);
    string gen = msg.substr(sp + 1);
    cout << "Received Frame    : " << frame << endl;
    cout << "Generator         : " << gen << endl;
    string rem = getRemainder(frame, gen);
    cout << "Remainder         : " << rem << endl;
    if (rem.find('1') == string::npos)
        cout << "Result: No Error Detected!\n";
    else
        cout << "Result: Error Detected in Frame!\n";
    closesocket(clientSock);
    closesocket(serverSock);
    WSACleanup();
    return 0;
}
