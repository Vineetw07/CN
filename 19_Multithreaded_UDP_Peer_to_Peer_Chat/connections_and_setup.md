# Experiment 19: Connections, Required Components & Setup Guide

## 1. Required Components & Software

| Component | Detail | Purpose |
| :--- | :--- | :--- |
| **C++ Compiler** | `g++` (C++11 with Winsock2 `-lws2_32`) | Compiles multithreaded UDP peer application `udp_chat_peer.cpp` |
| **Concurrency API** | Win32 Threading (`CreateThread` / `windows.h`) | Runs simultaneous background `recvfrom()` and foreground `sendto()` |
| **Wireshark + Npcap** | Wireshark with **Npcap Loopback Adapter** | Captures full-duplex UDP chat datagrams on `127.0.0.1` |

---

## 2. Peer-to-Peer Socket Connections Table

| Instance | Peer Name | Local Bind Port | Target Peer IP : Port | Direction |
| :--- | :--- | :---: | :--- | :--- |
| **Terminal 1** | `Peer1` | `8888` | `127.0.0.1:9999` | Full-Duplex UDP (`SOCK_DGRAM`) |
| **Terminal 2** | `Peer2` | `9999` | `127.0.0.1:8888` | Full-Duplex UDP (`SOCK_DGRAM`) |

---

## 3. Step-by-Step Execution & Wireshark Capture Setup

1. **Start Wireshark Capture:**
   - Open **Wireshark** $\rightarrow$ select **Adapter for loopback traffic capture**.
   - Apply display filter: `udp.port in {8888, 9999}` (or `udp.port == 5001` in reference trace).
2. **Compile C++ Peer Program:**
   ```powershell
   g++ -std=c++11 cpp/udp_chat_peer.cpp -o udp_chat_peer.exe -lws2_32
   ```
3. **Launch Both Peers Concurrently:**
   - Terminal 1 (`Peer1`): `.\udp_chat_peer.exe Peer1 8888 9999`
   - Terminal 2 (`Peer2`): `.\udp_chat_peer.exe Peer2 9999 8888`
4. **Verify Full-Duplex Messaging:** Type messages simultaneously in either terminal and observe instant delivery without blocking.
