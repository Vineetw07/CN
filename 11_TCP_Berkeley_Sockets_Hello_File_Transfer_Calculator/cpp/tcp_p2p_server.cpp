#include <iostream>
#include <winsock2.h>
#include <string>
#include <sstream>

using namespace std;

string generate_answer(const string& q) {
    if (q == "What is DNS?") {
        return "DNS translates domain names to IP addresses.";
    }
    if (q == "What is TCP?") {
        return "TCP is a connection-oriented, reliable transport protocol.";
    }
    if (q == "What is UDP?") {
        return "UDP is a connectionless, datagram-based transport protocol.";
    }
    if (q == "Who are you?") {
        return "I am the TCP P2P Knowledge Server.";
    }
    if (q.find("Calculate ") == 0) {
        string expr = q.substr(10);
        stringstream ss(expr);
        double a = 0, b = 0;
        char op = ' ';
        if (ss >> a >> op >> b) {
            long long ia = (long long)a, ib = (long long)b;
            if (a == ia && b == ib && op != '/') {
                if (op == '+') return to_string(ia + ib);
                if (op == '-') return to_string(ia - ib);
                if (op == '*') return to_string(ia * ib);
            }
            if (op == '+') return to_string(a + b);
            if (op == '-') return to_string(a - b);
            if (op == '*') return to_string(a * b);
            if (op == '/') {
                if (b != 0) return to_string(a / b);
                return "Error: Division by zero.";
            }
            return "Error: Unknown operator.";
        }
    }
    return "Server processed query: " + q;
}

int main(int argc, char* argv[]) {
    int port = 8080;
    if (argc >= 2) {
        port = atoi(argv[1]);
    }
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    SOCKET server_sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);
    bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_sock, SOMAXCONN);
    cout << "TCP Server listening on port " << port << "..." << endl;
    sockaddr_in client_addr;
    int client_len = sizeof(client_addr);
    SOCKET client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &client_len);
    cout << "Client connected." << endl;
    char buffer[1024];
    while (true) {
        int bytes = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) {
            break;
        }
        buffer[bytes] = '\0';
        string question(buffer);
        if (question == "exit") {
            cout << "Client closed connection." << endl;
            break;
        }
        cout << "Client asks: " << question << endl;
        string answer = generate_answer(question);
        cout << "Server answers: " << answer << endl;
        send(client_sock, answer.c_str(), answer.length(), 0);
    }
    closesocket(client_sock);
    closesocket(server_sock);
    WSACleanup();
    return 0;
}
