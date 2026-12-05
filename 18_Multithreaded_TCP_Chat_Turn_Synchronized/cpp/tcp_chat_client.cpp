#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

using namespace std;

DWORD WINAPI receive_messages(LPVOID param) {
    SOCKET sock = (SOCKET)(UINT_PTR)param;
    char buffer[1024];
    while (true) {
        int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) {
            cout << "Disconnected from server" << endl;
            break;
        }
        buffer[bytes] = '\0';
        cout << buffer << endl;
    }
    return 0;
}

int main(int argc, char* argv[]) {
    string name = "";
    string ip = "127.0.0.1";
    int port = 8080;
    if (argc >= 2) {
        name = argv[1];
    }
    if (argc >= 3) {
        ip = argv[2];
    }
    if (argc >= 4) {
        port = atoi(argv[3]);
    }
    if (name.empty()) {
        cout << "Enter username: ";
        getline(cin, name);
        if (name.empty()) {
            name = "User";
        }
    }
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip.c_str());
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        cout << "Connection failed" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }
    cout << "Connected to server" << endl;
    HANDLE recv_thread = CreateThread(NULL, 0, receive_messages, (LPVOID)(UINT_PTR)sock, 0, NULL);
    string msg;
    while (getline(cin, msg)) {
        if (msg == "exit") {
            break;
        }
        if (!msg.empty()) {
            string formatted = name + ": " + msg;
            send(sock, formatted.c_str(), formatted.length(), 0);
        }
    }
    closesocket(sock);
    if (recv_thread != NULL) {
        WaitForSingleObject(recv_thread, 500);
        CloseHandle(recv_thread);
    }
    WSACleanup();
    return 0;
}
