#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

using namespace std;

SOCKET clients[3];
CRITICAL_SECTION chat_lock;
int current_turn = 1;
int current_round = 1;
string round_messages[3];

void broadcast_all(const string& msg) {
    for (int i = 0; i < 3; ++i) {
        if (clients[i] != INVALID_SOCKET) {
            send(clients[i], msg.c_str(), msg.length(), 0);
        }
    }
}

void send_to_client(int id, const string& msg) {
    if (id >= 1 && id <= 3 && clients[id - 1] != INVALID_SOCKET) {
        send(clients[id - 1], msg.c_str(), msg.length(), 0);
    }
}

struct ClientArg {
    int id;
    SOCKET sock;
};

DWORD WINAPI handle_client(LPVOID param) {
    ClientArg* arg = (ClientArg*)param;
    int id = arg->id;
    SOCKET sock = arg->sock;
    delete arg;
    char buffer[1024];
    while (true) {
        int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) {
            EnterCriticalSection(&chat_lock);
            cout << "Client " << id << " disconnected." << endl;
            clients[id - 1] = INVALID_SOCKET;
            LeaveCriticalSection(&chat_lock);
            break;
        }
        buffer[bytes] = '\0';
        string text(buffer);
        while (!text.empty() && (text.back() == '\r' || text.back() == '\n')) {
            text.pop_back();
        }
        if (text.empty()) {
            continue;
        }
        if (text == "exit") {
            EnterCriticalSection(&chat_lock);
            cout << "Client " << id << " exited." << endl;
            clients[id - 1] = INVALID_SOCKET;
            LeaveCriticalSection(&chat_lock);
            break;
        }
        EnterCriticalSection(&chat_lock);
        if (current_turn != id) {
            cout << "[TURN VIOLATION] Client " << id << " tried to reply before Client " << current_turn << " has replied." << endl;
            string warn = "[Server Error]: Cannot reply! Client " + to_string(current_turn) + " must reply first.\n";
            send_to_client(id, warn);
            LeaveCriticalSection(&chat_lock);
            continue;
        }
        round_messages[id - 1] = text;
        cout << "[Round " << current_round << "] Client " << id << ": " << text << endl;
        string bcast_msg = "Client " + to_string(id) + ": " + text + "\n";
        broadcast_all(bcast_msg);
        if (current_turn == 1) {
            current_turn = 2;
            cout << "Turn advanced: Waiting for Client 2." << endl;
            broadcast_all("[Turn]: Client 1 has replied. Now waiting for Client 2...\n");
            send_to_client(2, "[Action]: It is your turn! Enter your message:\n");
        } else if (current_turn == 2) {
            current_turn = 3;
            cout << "Turn advanced: Waiting for Client 3." << endl;
            broadcast_all("[Turn]: Client 2 has replied. Now waiting for Client 3...\n");
            send_to_client(3, "[Action]: It is your turn! Enter your message:\n");
        } else if (current_turn == 3) {
            cout << "========================================" << endl;
            cout << "Round " << current_round << " Synchronized Dialogue Complete:" << endl;
            cout << "Client 1: " << round_messages[0] << endl;
            cout << "Client 2: " << round_messages[1] << endl;
            cout << "Client 3: " << round_messages[2] << endl;
            cout << "========================================" << endl;
            string summary = "\n========================================\n[Round " + to_string(current_round) + " Dialogue Summary]\nClient 1: " + round_messages[0] + "\nClient 2: " + round_messages[1] + "\nClient 3: " + round_messages[2] + "\n========================================\n\n";
            broadcast_all(summary);
            current_round++;
            current_turn = 1;
            cout << "Starting synchronized round " << current_round << "." << endl;
            string next_round = "=== Round " + to_string(current_round) + " Started ===\n[Turn]: It is Client 1's turn to speak.\n";
            broadcast_all(next_round);
            send_to_client(1, "[Action]: It is your turn! Enter your message:\n");
        }
        LeaveCriticalSection(&chat_lock);
    }
    closesocket(sock);
    return 0;
}

int main(int argc, char* argv[]) {
    int port = 8082;
    if (argc >= 2) {
        port = atoi(argv[1]);
    }
    for (int i = 0; i < 3; ++i) {
        clients[i] = INVALID_SOCKET;
    }
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    InitializeCriticalSection(&chat_lock);
    SOCKET server_sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);
    bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_sock, SOMAXCONN);
    cout << "Synchronized TCP Chat Server listening on port " << port << "..." << endl;
    cout << "Waiting for exactly 3 clients to connect..." << endl;
    for (int i = 0; i < 3; ++i) {
        sockaddr_in client_addr;
        int client_len = sizeof(client_addr);
        SOCKET sock = accept(server_sock, (struct sockaddr*)&client_addr, &client_len);
        clients[i] = sock;
        cout << "Client " << (i + 1) << " connected." << endl;
        string welcome = "[Server]: You are connected as Client " + to_string(i + 1) + ". (" + to_string(i + 1) + "/3 clients connected)\n";
        send(sock, welcome.c_str(), welcome.length(), 0);
    }
    cout << "All 3 clients connected. Starting synchronized round 1." << endl;
    cout << "Turn: Client 1 must reply first." << endl;
    string start_msg = "\nAll 3 clients connected.\n=== Round 1 Started ===\n[Turn]: It is Client 1's turn to speak.\n";
    broadcast_all(start_msg);
    send_to_client(1, "[Action]: It is your turn! Enter your message:\n");
    send_to_client(2, "[Wait]: Please wait for Client 1 to reply...\n");
    send_to_client(3, "[Wait]: Please wait for Client 1 to reply...\n");
    HANDLE threads[3];
    for (int i = 0; i < 3; ++i) {
        ClientArg* arg = new ClientArg();
        arg->id = i + 1;
        arg->sock = clients[i];
        threads[i] = CreateThread(NULL, 0, handle_client, arg, 0, NULL);
    }
    WaitForMultipleObjects(3, threads, TRUE, INFINITE);
    for (int i = 0; i < 3; ++i) {
        if (threads[i] != NULL) {
            CloseHandle(threads[i]);
        }
    }
    DeleteCriticalSection(&chat_lock);
    closesocket(server_sock);
    WSACleanup();
    return 0;
}
