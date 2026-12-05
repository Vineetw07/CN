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
    #include <sys/time.h>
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

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cout << "Usage: " << argv[0] << " <receiver_ip> <file_path>" << endl;
        cout << "Example: " << argv[0] << " 127.0.0.1 notes.pdf" << endl;
        return 1;
    }

    string ip = argv[1];
    string filepath = argv[2];

#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);

#ifdef _WIN32
    DWORD timeout = 2000;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));
#else
    struct timeval tv;
    tv.tv_sec = 2;
    tv.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (char*)&tv, sizeof(tv));
#endif

    sockaddr_in receiver_addr;
    memset(&receiver_addr, 0, sizeof(receiver_addr));
    receiver_addr.sin_family = AF_INET;
    receiver_addr.sin_port = htons(PORT);
    receiver_addr.sin_addr.s_addr = inet_addr(ip.c_str());

    ifstream file(filepath, ios::binary);
    if (!file.is_open()) {
        cout << "Error opening file: " << filepath << endl;
        return 1;
    }

    file.seekg(0, ios::end);
    long long filesize = file.tellg();
    file.seekg(0, ios::beg);

    string filename = filepath;
    size_t slash = filename.find_last_of("\\/");
    if (slash != string::npos) {
        filename = filename.substr(slash + 1);
    }

    cout << "Sending " << filename << " (" << filesize << " bytes) to " << ip << ":" << PORT << endl;

    Packet pkt;
    memset(&pkt, 0, sizeof(pkt));
    strncpy(pkt.filename, filename.c_str(), sizeof(pkt.filename) - 1);

    int seq = 1;
    long long total_sent = 0;
    socklen_t addr_len = sizeof(receiver_addr);

    while (total_sent < filesize || filesize == 0) {
        file.read(pkt.data, sizeof(pkt.data));
        pkt.size = (int)file.gcount();
        pkt.seq = seq;
        total_sent += pkt.size;
        pkt.is_last = (total_sent >= filesize) ? 1 : 0;

        while (true) {
            sendto(sockfd, (char*)&pkt, sizeof(pkt), 0, (sockaddr*)&receiver_addr, sizeof(receiver_addr));
            cout << "Sent packet " << pkt.seq << " (" << pkt.size << " bytes)" << endl;

            int ack = 0;
            int recv_res = recvfrom(sockfd, (char*)&ack, sizeof(ack), 0, (sockaddr*)&receiver_addr, &addr_len);

            if (recv_res > 0 && ack == pkt.seq) {
                cout << "Received ACK " << ack << endl;
                break;
            } else {
                cout << "Timeout or lost packet. Retrying packet " << pkt.seq << "..." << endl;
            }
        }

        seq++;
        if (pkt.is_last) break;
    }

    file.close();
    cout << "File transfer completed successfully." << endl;

    closesocket(sockfd);

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}
