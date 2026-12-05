# Experiment 11: Connections, Required Components & Setup Guide

## 1. Required Components & Software

| Component | Detail | Purpose |
| :--- | :--- | :--- |
| **C++ Compiler** | `g++` (MinGW / GCC with Winsock2) | Compiles TCP server & client programs (`-lws2_32`) |
| **Network Stack** | Windows Winsock2 (`ws2_32.lib`) | Provides BSD socket primitives (`socket`, `bind`, `listen`, `accept`, `connect`, `send`, `recv`) |
| **Wireshark + Npcap** | Wireshark with **Npcap Loopback Adapter** | Captures TCP 3-way handshake, payload streams, and 4-way teardown |
| **Test File** | [cpp/sample_file.txt](cpp/sample_file.txt) | Sample text file transferred during Feature 2 |

---

## 2. Socket & Network Topologies

| Mode | Topology | Server IP : Port | Client Connection | Wireshark Interface |
| :--- | :--- | :--- | :--- | :--- |
| **Loopback (Single PC)** | `127.0.0.1` $\leftrightarrow$ `127.0.0.1` | `0.0.0.0:8080` | `127.0.0.1:8080` | Npcap Loopback Adapter |
| **Wired LAN** | Laptop A $\leftrightarrow$ Switch/Cable $\leftrightarrow$ Laptop B | `192.168.1.10:8080` | `192.168.1.10:8080` | Ethernet |
| **Wireless LAN** | Host A $\leftrightarrow$ Wi-Fi $\leftrightarrow$ Host B | `192.168.43.100:8080` | `192.168.43.100:8080` | Wi-Fi |

---

## 3. Step-by-Step Execution & Wireshark Capture Setup

1. **Start Wireshark Capture:**
   - Open **Wireshark** $\rightarrow$ select **Adapter for loopback traffic capture** (or Ethernet/Wi-Fi for 2 machines).
   - Set display filter: `tcp.port == 8080` (or `tcp.port in {3333, 3334}` for reference traces).
2. **Compile C++ Programs:**
   ```powershell
   g++ -std=c++11 cpp/server.cpp -o server.exe -lws2_32
   g++ -std=c++11 cpp/client.cpp -o client.exe -lws2_32
   ```
   *(For the P2P Knowledge Server variant:)*
   ```powershell
   g++ -std=c++11 cpp/tcp_p2p_server.cpp -o tcp_p2p_server.exe -lws2_32
   g++ -std=c++11 cpp/tcp_p2p_client.cpp -o tcp_p2p_client.exe -lws2_32
   ```
3. **Run Server (Terminal 1) and Client (Terminal 2):**
   ```powershell
   .\server.exe
   .\client.exe
   ```
4. **Test All 4 Menu Operations:** Say Hello, File Transfer (`cpp/sample_file.txt`), Arithmetic Calculator (`25 * 4`), Trigonometry Calculator (`sin deg 90`), and Exit (`FIN` handshake).
