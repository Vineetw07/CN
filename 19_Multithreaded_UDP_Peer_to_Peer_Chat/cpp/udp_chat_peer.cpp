#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

using namespace std;

struct PeerContext {
    SOCKET sock;
    volatile bool running;
};

DWORD WINAPI receive_worker(LPVOID param) {
    PeerContext* ctx = (PeerContext*)param;
    char buffer[1024];
    sockaddr_in from_addr;
    int from_len = sizeof(from_addr);
    while (ctx->running) {
        int bytes = recvfrom(ctx->sock, buffer, sizeof(buffer) - 1, 0, (struct sockaddr*)&from_addr, &from_len);
        if (bytes > 0) {
            buffer[bytes] = '\0';
            cout << buffer << endl;
        } else if (!ctx->running) {
            break;
        }
    }
    return 0;
}

int main(int argc, char* argv[]) {
    string name = "";
    int local_port = 8888;
    string remote_ip = "127.0.0.1";
    int remote_port = 9999;
    if (argc >= 2) {
        name = argv[1];
    }
    if (argc >= 3) {
        local_port = atoi(argv[2]);
    }
    if (argc >= 4) {
        remote_port = atoi(argv[3]);
    }
    if (argc >= 5) {
        remote_ip = argv[4];
    }
    if (name.empty()) {
        cout << "Enter username: ";
        getline(cin, name);
        if (name.empty()) {
            name = "Peer";
        }
    }
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in local_addr;
    local_addr.sin_family = AF_INET;
    local_addr.sin_addr.s_addr = INADDR_ANY;
    local_addr.sin_port = htons(local_port);
    if (bind(sock, (struct sockaddr*)&local_addr, sizeof(local_addr)) == SOCKET_ERROR) {
        cout << "Bind failed" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }
    sockaddr_in remote_addr;
    remote_addr.sin_family = AF_INET;
    remote_addr.sin_port = htons(remote_port);
    remote_addr.sin_addr.s_addr = inet_addr(remote_ip.c_str());
    PeerContext ctx;
    ctx.sock = sock;
    ctx.running = true;
    cout << "Peer " << name << " listening on port " << local_port << " targeting port " << remote_port << endl;
    HANDLE recv_thread = CreateThread(NULL, 0, receive_worker, &ctx, 0, NULL);
    string msg;
    while (getline(cin, msg)) {
        if (msg == "exit") {
            break;
        }
        if (!msg.empty()) {
            string formatted = name + ": " + msg;
            sendto(sock, formatted.c_str(), formatted.length(), 0, (struct sockaddr*)&remote_addr, sizeof(remote_addr));
        }
    }
    ctx.running = false;
    closesocket(sock);
    if (recv_thread != NULL) {
        WaitForSingleObject(recv_thread, 500);
        CloseHandle(recv_thread);
    }
    WSACleanup();
    return 0;
}
