# Experiment 11: TCP Berkeley Sockets — Hello, File Transfer & Calculator

## Objective
Build a TCP client-server application using Berkeley Socket primitives (`socket`, `bind`, `listen`, `accept`, `connect`, `send`, `recv`, `closesocket`) supporting four services: greeting exchange, file transfer, arithmetic calculation, and trigonometric evaluation.

## Theory & Concepts
- **Berkeley Socket Primitives:** `socket()` $\rightarrow$ `bind()` $\rightarrow$ `listen()` $\rightarrow$ `accept()` on the passive server; `socket()` $\rightarrow$ `connect()` on the active client; bidirectional `send()`/`recv()` stream I/O; `closesocket()` for 4-way `FIN` teardown.
- **P2P Q&A Model:** The client submits structured interactive queries (greetings, file payloads, arithmetic expressions, trig functions) and the server evaluates and replies over the reliable TCP byte stream.

## C++ Code
- **Main Client-Server Suite:**
  - [cpp/server.cpp](cpp/server.cpp) — Interactive TCP server (Port `8080`) handling Hello, File Transfer, Arithmetic, and Trigonometry.
  - [cpp/client.cpp](cpp/client.cpp) — Interactive menu-driven TCP client.
  - [cpp/sample_file.txt](cpp/sample_file.txt) — Sample payload file for file transfer verification.
- **P2P Knowledge Q&A Variant:**
  - [cpp/tcp_p2p_server.cpp](cpp/tcp_p2p_server.cpp)
  - [cpp/tcp_p2p_client.cpp](cpp/tcp_p2p_client.cpp)

### Compile & Run
```powershell
g++ -std=c++11 cpp/server.cpp -o server.exe -lws2_32
g++ -std=c++11 cpp/client.cpp -o client.exe -lws2_32
# Terminal 1:
.\server.exe
# Terminal 2:
.\client.exe
```

## Wireshark & Connections Documentation
- [wireshark_analysis.md](wireshark_analysis.md) — Socket-to-packet state machine, Wireshark display filters, and captured screenshots.
- [connections_and_setup.md](connections_and_setup.md) — Required libraries, wired/wireless/loopback topologies, and execution guide.
- [images/](images/) — `tcp_hello_wireshark.png`, `tcp_calc_wireshark.png`.
