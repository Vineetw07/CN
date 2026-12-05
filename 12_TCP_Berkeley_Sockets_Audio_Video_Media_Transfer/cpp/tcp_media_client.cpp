#include <iostream>
#include <fstream>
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

    string filepath;
    cout << "Enter media file path: ";
    if (!(cin >> filepath)) {
        WSACleanup();
        return 1;
    }

    ifstream file(filepath.c_str(), ios::binary | ios::ate);
    if (!file.is_open()) {
        cout << "Error: Unable to open file: " << filepath << endl;
        WSACleanup();
        return 1;
    }

    long long filesize = file.tellg();
    file.seekg(0, ios::beg);

    string filename = filepath;
    size_t pos = filename.find_last_of("\\/");
    if (pos != string::npos) {
        filename = filename.substr(pos + 1);
    }

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        cout << "Socket creation failed." << endl;
        file.close();
        WSACleanup();
        return 1;
    }

    sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(8888);

    if (connect(sock, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        cout << "Connection to server failed." << endl;
        file.close();
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server." << endl;

    string meta = filename + " " + to_string(filesize) + "\n";
    send(sock, meta.c_str(), (int)meta.length(), 0);

    string ack = "";
    char ch;
    while (recv(sock, &ch, 1, 0) > 0) {
        if (ch == '\n') break;
        ack += ch;
    }

    if (ack != "READY") {
        cout << "Error: Server not ready." << endl;
        file.close();
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Sending media file: " << filename << " (" << filesize << " bytes)" << endl;

    char buffer[4096];
    long long totalSent = 0;
    while (totalSent < filesize) {
        file.read(buffer, sizeof(buffer));
        streamsize bytesRead = file.gcount();
        if (bytesRead <= 0) break;
        int bytesSent = send(sock, buffer, (int)bytesRead, 0);
        if (bytesSent <= 0) break;
        totalSent += bytesSent;
    }
    file.close();

    string done = "";
    while (recv(sock, &ch, 1, 0) > 0) {
        if (ch == '\n') break;
        done += ch;
    }

    if (done == "COMPLETED") {
        cout << "File transfer complete: " << totalSent << " bytes sent." << endl;
    } else {
        cout << "Error: Incomplete transfer." << endl;
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
