# Experiment 18: Connections, Required Components & Setup Guide

## 1. Required Components & Software

| Component | Detail | Purpose |
| :--- | :--- | :--- |
| **C++ Compiler** | `g++` (C++11 with Winsock2 `-lws2_32`) | Compiles multithreaded TCP chat servers & clients |
| **Concurrency API** | Win32 Threads / Critical Sections (`windows.h`) | Manages concurrent client threads & turn-barrier synchronization |
| **Wireshark + Npcap** | Wireshark with **Npcap Loopback Adapter** | Captures multi-client TCP handshakes & broadcast chat relays |

---

## 2. Socket & Multi-Client Connections Table

| Variant | Server Address : Port | Connected Clients | Synchronization Model |
| :--- | :--- | :--- | :--- |
| **Turn-Synchronized Chat** (`tcp_sync_chat_*`) | `0.0.0.0:8082` | Exactly 3 (`Client 1`, `Client 2`, `Client 3`) | Strict Round Barrier (`C1 -> C2 -> C3`) |
| **Broadcast Chat** (`tcp_chat_*`) | `0.0.0.0:8080` | Multiple concurrent clients | Asynchronous relay to all connected peers |

---

## 3. Step-by-Step Execution & Wireshark Capture Setup

1. **Start Wireshark Capture:**
   - Select **Adapter for loopback traffic capture** and filter: `tcp.port == 8082` (or `tcp.port == 5000` in reference capture).
2. **Compile Turn-Synchronized Chat Server & Client:**
   ```powershell
   g++ -std=c++11 cpp/tcp_sync_chat_server.cpp -o tcp_sync_chat_server.exe -lws2_32
   g++ -std=c++11 cpp/tcp_sync_chat_client.cpp -o tcp_sync_chat_client.exe -lws2_32
   ```
3. **Run Server + 3 Client Terminals:**
   - Terminal 1: `.\tcp_sync_chat_server.exe`
   - Terminals 2, 3, 4: `.\tcp_sync_chat_client.exe` (connects as `Client 1`, `Client 2`, `Client 3`).
4. **Verify Turn Barrier:** Attempt to send from `Client 2` before `Client 1` replies — server rejects with `[Server Error]: Cannot reply! Client 1 must reply first.` Once all 3 reply in order, the round dialogue broadcasts to all clients.
