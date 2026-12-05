#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <vector>
#include <string>

using namespace std;

CRITICAL_SECTION clients_lock;
vector<SOCKET> clients;

DWORD WINAPI handle_client(LPVOID param) {
    SOCKET client_sock = (SOCKET)(UINT_PTR)param;
    char buffer[1024];
    while (true) {
        int bytes = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) {
            break;
        }
        buffer[bytes] = '\0';
        EnterCriticalSection(&clients_lock);
        for (size_t i = 0; i < clients.size(); ++i) {
            if (clients[i] != client_sock) {
                send(clients[i], buffer, bytes, 0);
            }
        }
        LeaveCriticalSection(&clients_lock);
    }
    EnterCriticalSection(&clients_lock);
    for (size_t i = 0; i < clients.size(); ++i) {
        if (clients[i] == client_sock) {
            clients.erase(clients.begin() + i);
            break;
        }
    }
    LeaveCriticalSection(&clients_lock);
    closesocket(client_sock);
    cout << "Client disconnected" << endl;
    return 0;
}

int main(int argc, char* argv[]) {
    int port = 8080;
    if (argc >= 2) {
        port = atoi(argv[1]);
    }
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    InitializeCriticalSection(&clients_lock);
    SOCKET server_sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);
    bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_sock, SOMAXCONN);
    cout << "Server listening on port " << port << endl;
    while (true) {
        sockaddr_in client_addr;
        int client_len = sizeof(client_addr);
        SOCKET client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &client_len);
        if (client_sock == INVALID_SOCKET) {
            break;
        }
        EnterCriticalSection(&clients_lock);
        clients.push_back(client_sock);
        LeaveCriticalSection(&clients_lock);
        cout << "Client connected" << endl;
        HANDLE thread = CreateThread(NULL, 0, handle_client, (LPVOID)(UINT_PTR)client_sock, 0, NULL);
        if (thread != NULL) {
            CloseHandle(thread);
        }
    }
    DeleteCriticalSection(&clients_lock);
    closesocket(server_sock);
    WSACleanup();
    return 0;
}
