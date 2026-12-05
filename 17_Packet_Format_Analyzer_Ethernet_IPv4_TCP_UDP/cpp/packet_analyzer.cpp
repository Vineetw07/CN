#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cstdint>

using namespace std;

void printHexByte(uint8_t b) {
    cout << hex << uppercase << setw(2) << setfill('0') << (int)b << dec << setfill(' ');
}

void printHexWord(uint16_t w) {
    cout << "0x" << hex << uppercase << setw(4) << setfill('0') << (int)w << dec << setfill(' ');
}

void printMac(const uint8_t* mac) {
    for (int i = 0; i < 6; i++) {
        printHexByte(mac[i]);
        if (i < 5) cout << ":";
    }
    cout << endl;
}

void printIp(const uint8_t* ip) {
    cout << (int)ip[0] << "." << (int)ip[1] << "." << (int)ip[2] << "." << (int)ip[3] << endl;
}

void analyzePacket(const vector<uint8_t>& packet) {
    if (packet.size() < 14) {
        cout << "Error: Packet frame too small for Ethernet header." << endl;
        return;
    }

    cout << "\n=== ETHERNET FRAME HEADER ===" << endl;
    cout << "Destination MAC : ";
    printMac(&packet[0]);
    cout << "Source MAC      : ";
    printMac(&packet[6]);

    uint16_t etherType = ((uint16_t)packet[12] << 8) | packet[13];
    cout << "EtherType       : ";
    printHexWord(etherType);
    if (etherType == 0x0800) {
        cout << " (IPv4)";
    } else if (etherType == 0x0806) {
        cout << " (ARP)";
    } else if (etherType == 0x86DD) {
        cout << " (IPv6)";
    }
    cout << endl;

    if (etherType != 0x0800) {
        cout << "Non-IPv4 frame analysis not supported." << endl;
        return;
    }

    size_t ipOffset = 14;
    if (packet.size() < ipOffset + 20) {
        cout << "Error: Packet frame too small for IPv4 header." << endl;
        return;
    }

    uint8_t verIhl = packet[ipOffset];
    uint8_t version = (verIhl >> 4) & 0x0F;
    uint8_t ihl = (verIhl & 0x0F);
    size_t ipHeaderLen = ihl * 4;
    uint8_t tos = packet[ipOffset + 1];
    uint16_t totalLen = ((uint16_t)packet[ipOffset + 2] << 8) | packet[ipOffset + 3];
    uint16_t identification = ((uint16_t)packet[ipOffset + 4] << 8) | packet[ipOffset + 5];
    uint16_t flagsFrag = ((uint16_t)packet[ipOffset + 6] << 8) | packet[ipOffset + 7];
    bool df = (flagsFrag & 0x4000) != 0;
    bool mf = (flagsFrag & 0x2000) != 0;
    uint16_t fragOffset = flagsFrag & 0x1FFF;
    uint8_t ttl = packet[ipOffset + 8];
    uint8_t protocol = packet[ipOffset + 9];
    uint16_t checksum = ((uint16_t)packet[ipOffset + 10] << 8) | packet[ipOffset + 11];

    cout << "\n=== IPV4 HEADER ===" << endl;
    cout << "Version         : " << (int)version << endl;
    cout << "Header Length   : " << ipHeaderLen << " bytes (IHL=" << (int)ihl << ")" << endl;
    cout << "Type of Service : 0x" << hex << uppercase << setw(2) << setfill('0') << (int)tos << dec << setfill(' ') << endl;
    cout << "Total Length    : " << totalLen << " bytes" << endl;
    cout << "Identification  : ";
    printHexWord(identification);
    cout << endl;
    cout << "Flags           : DF=" << (df ? "1" : "0") << ", MF=" << (mf ? "1" : "0") << endl;
    cout << "Fragment Offset : " << fragOffset << endl;
    cout << "Time to Live    : " << (int)ttl << endl;
    cout << "Protocol        : " << (int)protocol;
    if (protocol == 6) cout << " (TCP)";
    else if (protocol == 17) cout << " (UDP)";
    else if (protocol == 1) cout << " (ICMP)";
    cout << endl;
    cout << "Header Checksum : ";
    printHexWord(checksum);
    cout << endl;
    cout << "Source IP       : ";
    printIp(&packet[ipOffset + 12]);
    cout << "Destination IP  : ";
    printIp(&packet[ipOffset + 16]);

    size_t transportOffset = ipOffset + ipHeaderLen;

    if (protocol == 6) {
        if (packet.size() < transportOffset + 20) {
            cout << "Error: Packet frame too small for TCP header." << endl;
            return;
        }

        uint16_t srcPort = ((uint16_t)packet[transportOffset] << 8) | packet[transportOffset + 1];
        uint16_t dstPort = ((uint16_t)packet[transportOffset + 2] << 8) | packet[transportOffset + 3];
        uint32_t seqNum = ((uint32_t)packet[transportOffset + 4] << 24) |
                          ((uint32_t)packet[transportOffset + 5] << 16) |
                          ((uint32_t)packet[transportOffset + 6] << 8) |
                          (uint32_t)packet[transportOffset + 7];
        uint32_t ackNum = ((uint32_t)packet[transportOffset + 8] << 24) |
                          ((uint32_t)packet[transportOffset + 9] << 16) |
                          ((uint32_t)packet[transportOffset + 10] << 8) |
                          (uint32_t)packet[transportOffset + 11];
        uint8_t dataOffset = (packet[transportOffset + 12] >> 4) & 0x0F;
        size_t tcpHeaderLen = dataOffset * 4;
        uint8_t flags = packet[transportOffset + 13];
        uint16_t window = ((uint16_t)packet[transportOffset + 14] << 8) | packet[transportOffset + 15];
        uint16_t tcpChecksum = ((uint16_t)packet[transportOffset + 16] << 8) | packet[transportOffset + 17];
        uint16_t urgentPtr = ((uint16_t)packet[transportOffset + 18] << 8) | packet[transportOffset + 19];
        int payloadSize = (int)totalLen - (int)ipHeaderLen - (int)tcpHeaderLen;
        if (payloadSize < 0) payloadSize = 0;

        cout << "\n=== TCP HEADER ===" << endl;
        cout << "Source Port     : " << srcPort << endl;
        cout << "Destination Port: " << dstPort << endl;
        cout << "Sequence Number : " << seqNum << endl;
        cout << "Acknowledge Num : " << ackNum << endl;
        cout << "Header Length   : " << tcpHeaderLen << " bytes (Offset=" << (int)dataOffset << ")" << endl;
        cout << "Flags           : [ ";
        if (flags & 0x20) cout << "URG ";
        if (flags & 0x10) cout << "ACK ";
        if (flags & 0x08) cout << "PSH ";
        if (flags & 0x04) cout << "RST ";
        if (flags & 0x02) cout << "SYN ";
        if (flags & 0x01) cout << "FIN ";
        cout << "]" << endl;
        cout << "Window Size     : " << window << endl;
        cout << "Checksum        : ";
        printHexWord(tcpChecksum);
        cout << endl;
        cout << "Urgent Pointer  : " << urgentPtr << endl;
        cout << "Payload Length  : " << payloadSize << " bytes" << endl;

    } else if (protocol == 17) {
        if (packet.size() < transportOffset + 8) {
            cout << "Error: Packet frame too small for UDP header." << endl;
            return;
        }

        uint16_t srcPort = ((uint16_t)packet[transportOffset] << 8) | packet[transportOffset + 1];
        uint16_t dstPort = ((uint16_t)packet[transportOffset + 2] << 8) | packet[transportOffset + 3];
        uint16_t udpLen = ((uint16_t)packet[transportOffset + 4] << 8) | packet[transportOffset + 5];
        uint16_t udpChecksum = ((uint16_t)packet[transportOffset + 6] << 8) | packet[transportOffset + 7];
        int payloadSize = (int)udpLen - 8;
        if (payloadSize < 0) payloadSize = 0;

        cout << "\n=== UDP HEADER ===" << endl;
        cout << "Source Port     : " << srcPort << endl;
        cout << "Destination Port: " << dstPort << endl;
        cout << "Length          : " << udpLen << " bytes" << endl;
        cout << "Checksum        : ";
        printHexWord(udpChecksum);
        cout << endl;
        cout << "Payload Length  : " << payloadSize << " bytes" << endl;
    }
}

int main() {
    vector<uint8_t> tcpFrame = {
        0x00, 0x0C, 0x29, 0x4F, 0x8E, 0x35,
        0x00, 0x50, 0x56, 0xC0, 0x00, 0x08,
        0x08, 0x00,
        0x45, 0x00, 0x00, 0x3C,
        0x1C, 0x6B, 0x40, 0x00,
        0x40, 0x06, 0x72, 0xC2,
        0xC0, 0xA8, 0x01, 0x69,
        0x5D, 0xB8, 0xD8, 0x22,
        0xC3, 0x50, 0x00, 0x50,
        0x00, 0x00, 0x00, 0x01,
        0x00, 0x00, 0x00, 0x00,
        0x70, 0x02, 0xFA, 0xF0,
        0x27, 0x94, 0x00, 0x00,
        0x02, 0x04, 0x05, 0xB4,
        0x01, 0x03, 0x03, 0x08
    };

    vector<uint8_t> udpFrame = {
        0x00, 0x0C, 0x29, 0x4F, 0x8E, 0x35,
        0x00, 0x50, 0x56, 0xC0, 0x00, 0x08,
        0x08, 0x00,
        0x45, 0x00, 0x00, 0x2E,
        0x2D, 0x4E, 0x00, 0x00,
        0x40, 0x11, 0x8E, 0x14,
        0xC0, 0xA8, 0x01, 0x69,
        0x08, 0x08, 0x08, 0x08,
        0xC4, 0x00, 0x00, 0x35,
        0x00, 0x1A, 0xE2, 0xC8,
        0x12, 0x34, 0x01, 0x00,
        0x00, 0x01, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x03, 0x77, 0x77, 0x77,
        0x00, 0x00, 0x01, 0x00
    };

    int choice;
    while (true) {
        cout << "\n1. Analyze TCP Packet Frame" << endl;
        cout << "2. Analyze UDP Packet Frame" << endl;
        cout << "3. Analyze Both Packet Frames" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter choice: ";
        if (!(cin >> choice)) break;

        if (choice == 1) {
            analyzePacket(tcpFrame);
        } else if (choice == 2) {
            analyzePacket(udpFrame);
        } else if (choice == 3) {
            cout << "\n>>> Frame 1: TCP Packet Frame <<<";
            analyzePacket(tcpFrame);
            cout << "\n>>> Frame 2: UDP Packet Frame <<<";
            analyzePacket(udpFrame);
        } else if (choice == 4) {
            break;
        } else {
            cout << "Invalid choice." << endl;
        }
    }

    return 0;
}
