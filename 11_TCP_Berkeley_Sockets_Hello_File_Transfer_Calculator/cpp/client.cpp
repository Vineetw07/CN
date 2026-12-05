#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <winsock2.h>

using namespace std;

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSAStartup failed." << endl;
        return 1;
    }

    SOCKET sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        cout << "Error creating socket." << endl;
        WSACleanup();
        return 1;
    }

    string server_ip;
    cout << "Enter Server IP [default 127.0.0.1 for local, or LAN/Wi-Fi IP]: ";
    getline(cin, server_ip);
    if (server_ip.empty()) server_ip = "127.0.0.1";

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(server_ip.c_str());

    cout << "Connecting to server " << server_ip << ":" << PORT << "..." << endl;
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        cout << "Connection failed! Make sure server.exe is running." << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }
    cout << "Connected to Server successfully!\n";

    int choice;
    while (true) {
        cout << "\n---------------- MENU ----------------\n";
        cout << "1. Say Hello to Server\n";
        cout << "2. File Transfer\n";
        cout << "3. Calculator (Arithmetic)\n";
        cout << "4. Calculator (Trigonometry)\n";
        cout << "5. Exit\n";
        cout << "--------------------------------------\n";
        cout << "Enter your choice (1-5): ";
        cin >> choice;

        if (choice == 1) {
            cin.ignore();
            cout << "Enter greeting message: ";
            string hello;
            getline(cin, hello);
            if (hello.empty()) hello = "Hello from Client!";

            string packet = "HELLO " + hello;
            send(sock, packet.c_str(), packet.length(), 0);

            memset(buffer, 0, BUFFER_SIZE);
            recv(sock, buffer, BUFFER_SIZE - 1, 0);
            cout << "Server Reply: " << buffer << endl;
        }

        else if (choice == 2) {
            string filename;
            cout << "Enter file path to send (e.g., sample_file.txt): ";
            cin >> filename;

            ifstream file(filename.c_str(), ios::binary | ios::ate);
            if (!file) {
                cout << "Error: File not found!" << endl;
                continue;
            }
            long long filesize = file.tellg();
            file.seekg(0, ios::beg);

            string meta = "FILE " + filename + " " + to_string(filesize);
            send(sock, meta.c_str(), meta.length(), 0);

            memset(buffer, 0, BUFFER_SIZE);
            recv(sock, buffer, BUFFER_SIZE - 1, 0);

            cout << "Streaming file to server..." << endl;
            while (!file.eof()) {
                file.read(buffer, BUFFER_SIZE);
                int bytesRead = file.gcount();
                if (bytesRead > 0) {
                    send(sock, buffer, bytesRead, 0);
                }
            }
            file.close();

            memset(buffer, 0, BUFFER_SIZE);
            recv(sock, buffer, BUFFER_SIZE - 1, 0);
            cout << "Server: " << buffer << endl;
        }

        else if (choice == 3) {
            string op;
            double a, b;
            cout << "Enter operator (+, -, *, /, %, ^): ";
            cin >> op;
            cout << "Enter first number : ";
            cin >> a;
            cout << "Enter second number: ";
            cin >> b;

            string packet = "ARITH " + op + " " + to_string(a) + " " + to_string(b);
            send(sock, packet.c_str(), packet.length(), 0);

            memset(buffer, 0, BUFFER_SIZE);
            recv(sock, buffer, BUFFER_SIZE - 1, 0);
            cout << "Server: " << buffer << endl;
        }

        else if (choice == 4) {
            string func, unit;
            double val;
            cout << "Enter function (sin, cos, tan, asin, acos, atan): ";
            cin >> func;
            cout << "Enter unit (deg / rad): ";
            cin >> unit;
            cout << "Enter value/angle: ";
            cin >> val;

            string packet = "TRIG " + func + " " + unit + " " + to_string(val);
            send(sock, packet.c_str(), packet.length(), 0);

            memset(buffer, 0, BUFFER_SIZE);
            recv(sock, buffer, BUFFER_SIZE - 1, 0);
            cout << "Server: " << buffer << endl;
        }

        else if (choice == 5) {
            send(sock, "EXIT", 4, 0);
            memset(buffer, 0, BUFFER_SIZE);
            recv(sock, buffer, BUFFER_SIZE - 1, 0);
            cout << "Server: " << buffer << endl;
            break;
        }
        else {
            cout << "Invalid choice. Please enter 1 to 5." << endl;
        }
    }

    closesocket(sock);
    WSACleanup();
    cout << "Disconnected from server.\n";
    return 0;
}
