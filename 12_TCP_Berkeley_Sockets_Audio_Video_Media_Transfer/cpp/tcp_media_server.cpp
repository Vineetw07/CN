#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <winsock2.h>

using namespace std;

int main() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSAStartup failed." << endl;
        return 1;
    }

    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == INVALID_SOCKET) {
        cout << "Socket creation failed." << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8888);

    if (bind(server_fd, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        cout << "Bind failed." << endl;
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    if (listen(server_fd, 5) == SOCKET_ERROR) {
        cout << "Listen failed." << endl;
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    cout << "Server listening on port 8888..." << endl;

    sockaddr_in client_addr;
    int client_addr_len = sizeof(client_addr);
    SOCKET client_fd = accept(server_fd, (sockaddr*)&client_addr, &client_addr_len);
    if (client_fd == INVALID_SOCKET) {
        cout << "Accept failed." << endl;
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    cout << "Client connected." << endl;

    string meta = "";
    char ch;
    while (recv(client_fd, &ch, 1, 0) > 0) {
        if (ch == '\n') break;
        meta += ch;
    }

    stringstream ss(meta);
    string filename;
    long long filesize = 0;
    ss >> filename >> filesize;

    if (filename.empty() || filesize <= 0) {
        cout << "Invalid file metadata received." << endl;
        closesocket(client_fd);
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    string savePath = "received_" + filename;
    ofstream outfile(savePath.c_str(), ios::binary);
    if (!outfile.is_open()) {
        cout << "Failed to create destination file." << endl;
        closesocket(client_fd);
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    string readyAck = "READY\n";
    send(client_fd, readyAck.c_str(), (int)readyAck.length(), 0);

    cout << "Receiving media file: " << filename << " (" << filesize << " bytes)" << endl;

    char buffer[4096];
    long long totalReceived = 0;
    while (totalReceived < filesize) {
        int bytesToRead = (filesize - totalReceived > 4096) ? 4096 : (int)(filesize - totalReceived);
        int bytesReceived = recv(client_fd, buffer, bytesToRead, 0);
        if (bytesReceived <= 0) break;
        outfile.write(buffer, bytesReceived);
        totalReceived += bytesReceived;
    }
    outfile.close();

    if (totalReceived == filesize) {
        string doneAck = "COMPLETED\n";
        send(client_fd, doneAck.c_str(), (int)doneAck.length(), 0);
        cout << "File received successfully: " << savePath << " (" << totalReceived << " bytes)" << endl;
    } else {
        cout << "File transfer incomplete. Received " << totalReceived << " of " << filesize << " bytes." << endl;
    }

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    return 0;
}
