# Experiment 14: Wireshark Packet Format Analysis (Ethernet, IPv4, TCP, UDP)

## Objective
Generate TCP and UDP traffic in Java (following Assignment 14 of the course PDF) and analyze the encapsulated **Ethernet II**, **IPv4**, **TCP**, and **UDP** packet headers in Wireshark.

## Java Code
- **TCP Traffic Pair:** [TCPServer.java](TCPServer.java) & [TCPClient.java](TCPClient.java) (Port `5000`)
- **UDP Traffic Pair:** [UDPReceiver.java](UDPReceiver.java) & [UDPSender.java](UDPSender.java) (Port `5001`)

### Run in VS Code Terminal
```powershell
javac TCPServer.java TCPClient.java UDPSender.java UDPReceiver.java

# TCP Test (2 terminals):
java TCPServer
java TCPClient

# UDP Test (2 terminals):
java UDPReceiver
java UDPSender
```

---

## Connections, Required Components & Setup

| Component | Role | Port | Filter |
| :--- | :--- | :---: | :--- |
| **JDK 8+** | Runs TCP & UDP test programs | — | — |
| `TCPServer` / `TCPClient` | Generates TCP handshake, `PSH/ACK`, `FIN` | `5000` | `tcp.port == 5000` |
| `UDPReceiver` / `UDPSender` | Sends UDP datagrams (`8`-byte UDP header) | `5001` | `udp.port == 5001` |
| **Wireshark + Npcap** | Captures frames on Loopback / Wi-Fi / Ethernet | — | See [tshark_filters.txt](tshark_filters.txt) |

---

## Wireshark Packet Format Dissection
- **Ethernet II (14 B):** Destination MAC (6B), Source MAC (6B), EtherType (`0x0800`).
- **IPv4 (20–60 B):** Version (`4`), IHL, Total Length, Identification, Flags, TTL, Protocol (`6`=TCP, `17`=UDP), Checksum, Src/Dst IP.
- **TCP (20–60 B):** Src/Dst Ports, Seq/Ack, Data Offset, Control Flags (`SYN`, `ACK`, `FIN`, `PSH`), Window Size.
- **UDP (8 B):** Src Port (2B), Dst Port (2B), Length (2B), Checksum (2B).

![Wireshark Packet List Pane](wireshark_packet_list.png)

![Expanded Ethernet II, IPv4, and TCP Header Flags](packet_format_ethernet_ipv4_tcp_flags_expanded.png)

![Wireshark IPv4 and TCP Protocol Details](wireshark_tcp_details.png)

![Wireshark IPv4 and UDP Protocol Details](wireshark_udp_details.png)
