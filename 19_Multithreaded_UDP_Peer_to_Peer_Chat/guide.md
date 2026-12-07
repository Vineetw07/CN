# Experiment 19: Multithreaded UDP Peer-to-Peer Chat Application

## Objective
Implement a serverless, full-duplex multithreaded UDP peer-to-peer chat application (`UDPChat.java`) using `DatagramSocket` and a background receiver thread, and inspect the UDP datagrams in Wireshark.

## Java Code
- [UDPChat.java](UDPChat.java) — Binds a local UDP port (e.g., `5001` or `5002`), starts a background receiver thread that prints incoming UTF-8 messages directly (`<name>: <msg>`), and sends outgoing messages from the main thread until `exit` is entered.

### Run in VS Code Terminal

#### Option A: Interactive Prompts
```powershell
javac UDPChat.java

# Terminal 1 (Peer 1):
java UDPChat
# Name: Alice | Your port: 5001 | Peer IP: (Enter for 127.0.0.1) | Peer port: 5002

# Terminal 2 (Peer 2):
java UDPChat
# Name: Bob   | Your port: 5002 | Peer IP: (Enter for 127.0.0.1) | Peer port: 5001
```

#### Option B: Command-Line Arguments
```powershell
# Syntax: java UDPChat <name> <myPort> <peerPort> [peerIP]
java UDPChat Alice 5001 5002
java UDPChat Bob 5002 5001
```

Type `exit` (case-insensitive) to close the socket and quit cleanly.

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
- **Observed Traffic:** Direct bidirectional UDP datagrams between ports `5001` and `5002` carrying `"<name>: <msg>"` payloads with zero connection handshake overhead.

![Wireshark Capture - Multithreaded UDP Chat (Course PDF)](udp_chat_pdf_wireshark.png)

![Wireshark Capture - UDP Chat Datagram Payload](udp_chat_wireshark.png)
