#include <iostream>
#include <winsock2.h>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    string ip = "127.0.0.1";
    int port = 8080;
    if (argc >= 2) {
        ip = argv[1];
    }
    if (argc >= 3) {
        port = atoi(argv[2]);
    }
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip.c_str());
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        cout << "Connection to server failed." << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }
    cout << "Connected to TCP Server." << endl;
    string question;
    while (true) {
        cout << "Client: Enter question (or exit): ";
        if (!getline(cin, question)) {
            break;
        }
        if (question.empty()) {
            continue;
        }
        send(sock, question.c_str(), question.length(), 0);
        if (question == "exit") {
            break;
        }
        char buffer[1024];
        int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) {
            cout << "Server disconnected." << endl;
            break;
        }
        buffer[bytes] = '\0';
        cout << "Server answers: " << buffer << endl;
    }
    closesocket(sock);
    WSACleanup();
    return 0;
}
