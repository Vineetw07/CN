# Experiment 18: Multithreaded TCP Chat Application

## Objective
Build a multithreaded TCP chat server (`ChatServer.java`) and client (`ChatClient.java`) in Java (following Assignment 18 of the course PDF) where the server spawns a dedicated thread per connected client on port `5000`, and inspect the session in Wireshark.

## Java Code
- [ChatServer.java](ChatServer.java) — `ServerSocket(5000)` spawning a new `Thread` for every client `accept()`.
- [ChatClient.java](ChatClient.java) — Connects to server IP on port `5000` with a background receiver thread and main sender loop (`exit` to quit).

### Run in VS Code Terminal
```powershell
javac ChatServer.java ChatClient.java
# Terminal 1 (Server):
java ChatServer
# Terminal 2+ (Clients - enter 127.0.0.1 as server IP):
java ChatClient
```

---

## Connections, Required Components & Setup

| Component | Role | Protocol | Address : Port | Interface |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Compiles & runs `ChatServer` / `ChatClient` | — | — | VS Code Terminal |
| `ChatServer` | Multithreaded TCP Server | `TCP` | `0.0.0.0:5000` | Npcap Loopback / LAN |
| `ChatClient` | Concurrent Client(s) | `TCP` | `127.0.0.1:5000` | Npcap Loopback / LAN |
| **Wireshark + Npcap** | Captures TCP chat session | — | Filter: `tcp.port == 5000` | Adapter for loopback traffic |

---

## Wireshark Analysis
- **Display Filter:** `tcp.port == 5000`
- **Observed Traffic:** 3-way handshake (`[SYN]`, `[SYN, ACK]`, `[ACK]`), server welcome greeting (`Len=27`), client messages, and echoed server responses (`[PSH, ACK]`).

![Wireshark Capture - Multithreaded TCP Chat Session (Course PDF)](tcp_chat_pdf_wireshark.png)

![Wireshark Capture - TCP Chat Broadcast Relay](tcp_chat_wireshark.png)

![Wireshark Capture - Full TCP Chat Session Filter](tcp_chat_full_session_wireshark.png)
