# Experiment 12: Connections, Required Components & Setup Guide

## 1. Required Components & Software

| Component | Detail | Purpose |
| :--- | :--- | :--- |
| **C++ Compiler** | `g++` (C++11 with Winsock2 `-lws2_32`) | Compiles `tcp_media_server.cpp` and `tcp_media_client.cpp` |
| **Sample Media Files** | [cpp/sample_audio.wav](cpp/sample_audio.wav), [cpp/sample_video.mp4](cpp/sample_video.mp4) | Binary multimedia payloads for integrity verification |
| **Wireshark + Npcap** | Wireshark with **Npcap Loopback Adapter** | Inspects high-throughput TCP segments & flow control windowing |

---

## 2. Socket & Network Connections Table

| Node | Role | Protocol | IP Address | Port | Chunk Size |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `tcp_media_server` | Receiver / Listener | `TCP` (`SOCK_STREAM`) | `0.0.0.0` | `8888` | `4096` bytes (`ios::binary`) |
| `tcp_media_client` | Sender / Client | `TCP` (`SOCK_STREAM`) | `127.0.0.1` | Ephemeral $\rightarrow$ `8888` | `4096` bytes (`ios::binary`) |

---

## 3. Step-by-Step Execution & Wireshark Capture Setup

1. **Start Wireshark Capture:**
   - Select **Adapter for loopback traffic capture** and apply filter: `tcp.port == 8888` (or `tcp.port == 3335` for reference trace).
2. **Compile Server & Client:**
   ```powershell
   g++ -std=c++11 cpp/tcp_media_server.cpp -o tcp_media_server.exe -lws2_32
   g++ -std=c++11 cpp/tcp_media_client.cpp -o tcp_media_client.exe -lws2_32
   ```
3. **Run Server (Terminal 1) and Client (Terminal 2):**
   ```powershell
   .\tcp_media_server.exe
   .\tcp_media_client.exe
   ```
4. **Verify Binary Integrity (SHA-256):**
   ```powershell
   Get-FileHash cpp/sample_audio.wav -Algorithm SHA256
   Get-FileHash received_sample_audio.wav -Algorithm SHA256
   ```
