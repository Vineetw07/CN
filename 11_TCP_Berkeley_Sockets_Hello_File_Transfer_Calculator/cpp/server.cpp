#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <cstring>
#include <winsock2.h>

using namespace std;

#define PORT 8080
#define BUFFER_SIZE 1024
#define PI 3.14159265

string solveArithmetic(string op, double a, double b) {
    ostringstream out;
    if (op == "+") out << "Result: " << a + b;
    else if (op == "-") out << "Result: " << a - b;
    else if (op == "*") out << "Result: " << a * b;
    else if (op == "/") {
        if (b == 0) return "Error: Division by zero!";
        out << "Result: " << a / b;
    }
    else if (op == "%") {
        if ((int)b == 0) return "Error: Modulo by zero!";
        out << "Result: " << ((int)a % (int)b);
    }
    else if (op == "^") out << "Result: " << pow(a, b);
    else return "Error: Invalid operator!";
    return out.str();
}

string solveTrig(string func, string unit, double val) {
    ostringstream out;
    double rad = (unit == "deg") ? (val * PI / 180.0) : val;

    if (func == "sin") out << "Result: " << sin(rad);
    else if (func == "cos") out << "Result: " << cos(rad);
    else if (func == "tan") {
        if (fabs(cos(rad)) < 1e-6) return "Error: Undefined (tan 90 deg)!";
        out << "Result: " << tan(rad);
    }
    else if (func == "asin") {
        if (val < -1 || val > 1) return "Error: Domain error for asin (-1 to 1)";
        double res = asin(val);
        if (unit == "deg") res = res * 180.0 / PI;
        out << "Result: " << res << " " << unit;
    }
    else if (func == "acos") {
        if (val < -1 || val > 1) return "Error: Domain error for acos (-1 to 1)";
        double res = acos(val);
        if (unit == "deg") res = res * 180.0 / PI;
        out << "Result: " << res << " " << unit;
    }
    else if (func == "atan") {
        double res = atan(val);
        if (unit == "deg") res = res * 180.0 / PI;
        out << "Result: " << res << " " << unit;
    }
    else return "Error: Invalid trig function!";
    return out.str();
}

int main() {

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSAStartup failed." << endl;
        return 1;
    }

    SOCKET server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    int addr_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == INVALID_SOCKET) {
        cout << "Error creating socket." << endl;
        WSACleanup();
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        cout << "Bind failed with error: " << WSAGetLastError() << endl;
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    listen(server_fd, 3);
    cout << "=============================================\n";
    cout << "   TCP SERVER (PEER 1) - LISTENING ON PORT " << PORT << "\n";
    cout << "=============================================\n";
    cout << "Waiting for client connection...\n";

    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_len);
    if (client_fd == INVALID_SOCKET) {
        cout << "Accept failed." << endl;
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }
    cout << "Client connected from: " << inet_ntoa(client_addr.sin_addr) << "\n" << endl;

    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
        if (bytes <= 0) break;

        string msg(buffer);
        istringstream iss(msg);
        string type;
        iss >> type;

        if (type == "HELLO") {
            string text;
            getline(iss, text);
            cout << "[Hello received from client]:" << text << endl;
            string reply = "Hello! Greeting received successfully.";
            send(client_fd, reply.c_str(), reply.length(), 0);
        }

        else if (type == "FILE") {
            string filename;
            long long filesize;
            iss >> filename >> filesize;

            cout << "\n[File Transfer] Receiving: " << filename << " (" << filesize << " bytes)..." << endl;
            send(client_fd, "OK", 2, 0);

            ofstream outfile("received_" + filename, ios::binary);
            long long received = 0;
            while (received < filesize) {
                int r = recv(client_fd, buffer, min((long long)BUFFER_SIZE, filesize - received), 0);
                if (r <= 0) break;
                outfile.write(buffer, r);
                received += r;
            }
            outfile.close();

            cout << "File saved as: received_" << filename << endl;
            string ack = "File transfer complete! Received " + to_string(received) + " bytes.";
            send(client_fd, ack.c_str(), ack.length(), 0);
        }

        else if (type == "ARITH") {
            string op;
            double a, b;
            iss >> op >> a >> b;
            cout << "\n[Arithmetic Request]: " << a << " " << op << " " << b << endl;
            string res = solveArithmetic(op, a, b);
            cout << "  " << res << endl;
            send(client_fd, res.c_str(), res.length(), 0);
        }

        else if (type == "TRIG") {
            string func, unit;
            double val;
            iss >> func >> unit >> val;
            cout << "\n[Trigonometry Request]: " << func << "(" << val << " " << unit << ")" << endl;
            string res = solveTrig(func, unit, val);
            cout << "  " << res << endl;
            send(client_fd, res.c_str(), res.length(), 0);
        }

        else if (type == "EXIT") {
            cout << "\nClient disconnected gracefully." << endl;
            send(client_fd, "BYE", 3, 0);
            break;
        }
    }

    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();
    cout << "Server closed.\n";
    return 0;
}
