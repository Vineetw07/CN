#define _WIN32_WINNT 0x0501
#include <iostream>
#include <string>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

void resolveHostname(string host) {
    size_t colon = host.find(':');
    if (colon != string::npos && (host.substr(0, colon) == "http" || host.substr(0, colon) == "https")) {
        host = host.substr(colon + 1);
        while (!host.empty() && host[0] == '/') {
            host = host.substr(1);
        }
    }
    size_t slash = host.find('/');
    if (slash != string::npos) {
        host = host.substr(0, slash);
    }
    addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo *res = NULL;
    if (getaddrinfo(host.c_str(), NULL, &hints, &res) != 0) {
        cout << "Error: Unable to resolve hostname." << endl;
        return;
    }
    cout << "IP Addresses for " << host << ":" << endl;
    for (addrinfo *p = res; p != NULL; p = p->ai_next) {
        char ipstr[NI_MAXHOST];
        if (getnameinfo(p->ai_addr, p->ai_addrlen, ipstr, sizeof(ipstr), NULL, 0, NI_NUMERICHOST) == 0) {
            if (p->ai_family == AF_INET) {
                cout << "IPv4: " << ipstr << endl;
            } else if (p->ai_family == AF_INET6) {
                cout << "IPv6: " << ipstr << endl;
            }
        }
    }
    freeaddrinfo(res);
}

void resolveIP(const string& ip) {
    sockaddr_in sa;
    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = inet_addr(ip.c_str());
    if (sa.sin_addr.s_addr == INADDR_NONE) {
        cout << "Error: Invalid IP address format." << endl;
        return;
    }
    char host[NI_MAXHOST];
    if (getnameinfo((sockaddr*)&sa, sizeof(sa), host, sizeof(host), NULL, 0, NI_NAMEREQD) == 0) {
        cout << "Hostname: " << host << endl;
    } else {
        cout << "Error: Hostname could not be found for given IP." << endl;
    }
}

int main() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSAStartup failed." << endl;
        return 1;
    }
    int choice;
    while (true) {
        cout << "1. Hostname to IP" << endl;
        cout << "2. IP to Hostname" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            break;
        }
        if (choice == 1) {
            string host;
            cout << "Enter Hostname/URL: ";
            cin >> host;
            resolveHostname(host);
        } else if (choice == 2) {
            string ip;
            cout << "Enter IP Address: ";
            cin >> ip;
            resolveIP(ip);
        } else if (choice == 3) {
            break;
        } else {
            cout << "Invalid choice." << endl;
        }
    }
    WSACleanup();
    return 0;
}
