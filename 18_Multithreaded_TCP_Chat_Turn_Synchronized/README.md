# Experiment 18: Multithreaded TCP Chat with Turn-Synchronized Multi-Client Barrier

## Objective
Build a multithreaded TCP chat server in C++ (Winsock2 + Win32 Threads) supporting multiple concurrent clients, enforcing a strict round-based turn barrier across 3 clients (`Client 1` $\rightarrow$ `Client 2` $\rightarrow$ `Client 3`), and analyzing the multi-stream session in Wireshark.

## C++ Code
- **Turn-Synchronized 3-Client Chat (Barrier Mode):**
  - [cpp/tcp_sync_chat_server.cpp](cpp/tcp_sync_chat_server.cpp)
  - [cpp/tcp_sync_chat_client.cpp](cpp/tcp_sync_chat_client.cpp)
- **General Multithreaded Broadcast Chat:**
  - [cpp/tcp_chat_server.cpp](cpp/tcp_chat_server.cpp)
  - [cpp/tcp_chat_client.cpp](cpp/tcp_chat_client.cpp)

### Compile & Run
```powershell
g++ -std=c++11 cpp/tcp_sync_chat_server.cpp -o tcp_sync_chat_server.exe -lws2_32
g++ -std=c++11 cpp/tcp_sync_chat_client.cpp -o tcp_sync_chat_client.exe -lws2_32
# Terminal 1:
.\tcp_sync_chat_server.exe
# Terminals 2, 3, 4:
.\tcp_sync_chat_client.exe
```

## Wireshark & Connections Documentation
- [wireshark_analysis.md](wireshark_analysis.md) — Multi-client TCP stream analysis and screenshots.
- [connections_and_setup.md](connections_and_setup.md) — Required components, socket ports, and 4-terminal launch guide.
- [images/](images/) — `tcp_chat_wireshark.png`, `tcp_chat_full_session_wireshark.png`.
