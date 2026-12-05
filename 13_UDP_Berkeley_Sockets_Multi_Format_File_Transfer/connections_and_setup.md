# Experiment 13: Connections, Required Components & Setup Guide

## 1. Required Components & Software

| Component | Detail | Purpose |
| :--- | :--- | :--- |
| **C++ Compiler** | `g++` (C++11 with Winsock2 `-lws2_32`) | Compiles UDP file transfer & P2P programs |
| **Sample Input File** | [cpp/sample_script.py](cpp/sample_script.py) | Test script file (supports `.py`, `.txt`, `.wav`, `.mp4`) |
| **Wireshark + Npcap** | Wireshark with **Npcap Loopback Adapter** | Captures connectionless UDP datagrams, framing headers, and ACKs |

---

## 2. Socket & Network Connections Table

| Program Variant | Sender / Client | Receiver / Server | Protocol | Port |
| :--- | :--- | :--- | :--- | :---: |
| **Multi-Format File Transfer** | `sender.exe <IP> <file>` | `receiver.exe` | `UDP` (`SOCK_DGRAM`) | `8080` |
| **P2P Q&A Variant** | `udp_p2p_client.exe` | `udp_p2p_server.exe` | `UDP` (`SOCK_DGRAM`) | `8081` |

---

## 3. Step-by-Step Execution & Wireshark Capture Setup

1. **Start Wireshark Capture:**
   - Open **Wireshark** $\rightarrow$ select **Adapter for loopback traffic capture**.
   - Apply display filter: `udp.port == 8080` (or `udp.port == 5001` for reference capture).
2. **Compile C++ Programs:**
   ```powershell
   g++ -std=c++11 cpp/receiver.cpp -o receiver.exe -lws2_32
   g++ -std=c++11 cpp/sender.cpp -o sender.exe -lws2_32
   ```
3. **Run Receiver (Terminal 1) and Sender (Terminal 2):**
   ```powershell
   .\receiver.exe
   .\sender.exe 127.0.0.1 cpp/sample_script.py
   ```
4. **Verify Output:** Confirm `received_sample_script.py` matches `cpp/sample_script.py` byte-for-byte.
