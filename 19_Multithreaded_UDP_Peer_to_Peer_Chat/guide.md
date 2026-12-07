# Experiment 19: Multithreaded UDP Peer-to-Peer Chat Application

## Objective
Implement a serverless, full-duplex multithreaded UDP peer-to-peer chat application (`UDPChat.java`, following Assignment 19 of the course PDF) using `DatagramSocket` and a dedicated receiver thread, and capture the UDP datagrams in Wireshark.

## Java Code
- [UDPChat.java](UDPChat.java) — Binds a local UDP port (`5001` or `5002`), starts a background `DatagramSocket.receive()` thread, and sends outgoing UTF-8 `DatagramPacket` messages from the main thread (`exit` to quit).

### Run in VS Code Terminal
```powershell
javac UDPChat.java

# Terminal 1 (Peer 1):
java UDPChat
# Enter your port: 5001 | peer IP: 127.0.0.1 | peer port: 5002

# Terminal 2 (Peer 2):
java UDPChat
# Enter your port: 5002 | peer IP: 127.0.0.1 | peer port: 5001
```

---

## Connections, Required Components & Setup

| Peer | Local Port | Target Peer IP : Port | Protocol | Interface |
| :--- | :---: | :--- | :--- | :--- |
| **Peer 1 (`UDPChat`)** | `5001` | `127.0.0.1:5002` | `UDP` (`DatagramSocket`) | Npcap Loopback / LAN |
| **Peer 2 (`UDPChat`)** | `5002` | `127.0.0.1:5001` | `UDP` (`DatagramSocket`) | Npcap Loopback / LAN |
| **Wireshark + Npcap** | — | Filter: `udp.port == 5001 \|\| udp.port == 5002` | — | Adapter for loopback traffic |

---

## Wireshark Analysis
- **Display Filter:** `udp.port == 5001 || udp.port == 5002`
- **Observed Traffic:** Direct bidirectional UDP datagrams between ports `5001` and `5002` with zero connection handshake overhead.

![Wireshark Capture - Multithreaded UDP Chat (Course PDF)](udp_chat_pdf_wireshark.png)

![Wireshark Capture - UDP Chat Datagram Payload](udp_chat_wireshark.png)
