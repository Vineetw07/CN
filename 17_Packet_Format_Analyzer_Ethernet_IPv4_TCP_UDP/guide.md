# Experiment 17: Packet Format Analyzer (Ethernet, IPv4, TCP, UDP)

## Objective
Generate TCP and UDP loopback packets in Java (`TCPServer.java` on port `5000` and `PacketAnalysis.java` sending TCP to `5000` and UDP to `5001`, following Assignment 17 of the course PDF) and analyze Ethernet, IP, TCP, and UDP packet formats in Wireshark.

## Java Code
- [TCPServer.java](TCPServer.java) — Listens on TCP port `5000` and accepts a client connection.
- [PacketAnalysis.java](PacketAnalysis.java) — Connects via TCP to `127.0.0.1:5000` and transmits a `"Hello from UDP"` datagram to `127.0.0.1:5001`.

### Run in VS Code Terminal
```powershell
javac TCPServer.java PacketAnalysis.java
# Terminal 1 (Start TCPServer first):
java TCPServer
# Terminal 2:
java PacketAnalysis
```

---

## Connections, Required Components & Setup

| Component | Role | Protocol | Address : Port | Wireshark Filter |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Runs `TCPServer` & `PacketAnalysis` | — | — | — |
| `TCPServer` | TCP Listener | `TCP` | `127.0.0.1:5000` | `tcp.port == 5000` |
| `PacketAnalysis` | TCP Client + UDP Sender | `TCP` + `UDP` | `127.0.0.1:5000`, `5001` | `eth`, `ip`, `tcp`, `udp` |
| **Wireshark + Npcap** | Captures loopback TCP/UDP frames | — | Loopback Adapter | `tcp.port == 5000` |

---

## Wireshark Analysis
- **Wireshark Filters:** `eth`, `ip`, `tcp`, `udp`, and `tcp.port == 5000`.
- **Captured Behavior:** Shows `[SYN]` $\rightarrow$ `[RST, ACK]` when `TCPServer` is stopped, followed by the full 3-way handshake (`SYN`, `SYN-ACK`, `ACK`) and 4-way teardown (`FIN, ACK`) once `TCPServer` is running.

![Wireshark Capture - TCP Handshake and Teardown on Port 5000](packet_analysis_wireshark.png)
