#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int choice;
    cout << "1. URL/Hostname to IP\n2. IP to URL/Hostname\nChoose (1 or 2): ";
    cin >> choice;

    if (choice == 1) {
        string url;
        cout << "Enter URL/Hostname (e.g. www.google.com): ";
        cin >> url;

        hostent* host = gethostbyname(url.c_str());
        if (host != NULL) {
            in_addr addr;
            addr.s_addr = *(u_long*)host->h_addr_list[0];
            cout << "IP Address: " << inet_ntoa(addr) << endl;
        } else {
            cout << "Could not resolve hostname.\n";
        }
    } else {
        string ipStr;
        cout << "Enter IP Address (e.g. 8.8.8.8): ";
        cin >> ipStr;

        unsigned long ip = inet_addr(ipStr.c_str());
        hostent* host = gethostbyaddr((char*)&ip, sizeof(ip), AF_INET);
        if (host != NULL) {
            cout << "Hostname / URL: " << host->h_name << endl;
        } else {
            cout << "Could not resolve IP address.\n";
        }
    }

    WSACleanup();
    return 0;
}

/*
THEORY:
DNS (Domain Name System) translates human-readable domain names (URLs) into IP
addresses (forward lookup) and IP addresses back into hostnames (reverse lookup).
Using Winsock, gethostbyname() performs forward DNS resolution and gethostbyaddr()
performs reverse DNS resolution via PTR records.
*/
