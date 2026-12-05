#include <iostream>
#include <fstream>
#include <cstring>

#ifdef _WIN32
    #include <winsock2.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #define closesocket close
#endif

using namespace std;

#define PORT 8080

struct Packet {
    char filename[100];
    int seq;
    int size;
    int is_last;
    char data[1024];
};

int main() {
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server_addr, client_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (sockaddr*)&server_addr, sizeof(server_addr));

    cout << "Receiver ready on port " << PORT << endl;
    cout << "Waiting for incoming file..." << endl;

    socklen_t client_len = sizeof(client_addr);
    Packet pkt;

    while (true) {
        ofstream file;
        int expected_seq = 1;
        string out_filename = "";

        while (true) {
            int bytes = recvfrom(sockfd, (char*)&pkt, sizeof(pkt), 0, (sockaddr*)&client_addr, &client_len);
            if (bytes <= 0) continue;

            if (pkt.seq == expected_seq) {

                if (pkt.seq == 1) {
                    out_filename = "received_" + string(pkt.filename);
                    file.open(out_filename, ios::binary);
                    cout << "\nReceiving: " << pkt.filename << " -> Saving as: " << out_filename << endl;
                }

                file.write(pkt.data, pkt.size);
                cout << "Received packet " << pkt.seq << " (" << pkt.size << " bytes)" << endl;

                int ack = pkt.seq;
                sendto(sockfd, (char*)&ack, sizeof(ack), 0, (sockaddr*)&client_addr, client_len);
                expected_seq++;

                if (pkt.is_last) {
                    file.close();
                    cout << "File transfer completed: " << out_filename << endl;
                    cout << "\nWaiting for next file..." << endl;
                    break;
                }
            } else {

                int ack = expected_seq - 1;
                sendto(sockfd, (char*)&ack, sizeof(ack), 0, (sockaddr*)&client_addr, client_len);
            }
        }
    }

    closesocket(sockfd);

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}
