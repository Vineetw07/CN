# Experiment 13: UDP Berkeley Sockets — Multi-Format File Transfer

## Objective
Implement reliable multi-format file transfer (`.py` scripts, `.txt` text, `.wav` audio, `.mp4` video) over connectionless UDP sockets (`SOCK_DGRAM`) using packet framing and application-level Stop-and-Wait ACKs, and analyze the datagrams in Wireshark.

## Theory & Concepts
- **UDP (`SOCK_DGRAM`):** Connectionless, message-oriented transport with an 8-byte header (Source Port, Destination Port, Length, Checksum) and no built-in reliability.
- **Reliable Framing over UDP:** Application headers carry filename, sequence number, chunk length, and last-packet flag; `SO_RCVTIMEO` (2 s timeout) triggers retransmission if an ACK is missed.

## C++ Code
- **UDP File Transfer:**
  - [cpp/sender.cpp](cpp/sender.cpp)
  - [cpp/receiver.cpp](cpp/receiver.cpp)
  - [cpp/sample_script.py](cpp/sample_script.py)
- **UDP P2P Knowledge Q&A Variant:**
  - [cpp/udp_p2p_server.cpp](cpp/udp_p2p_server.cpp)
  - [cpp/udp_p2p_client.cpp](cpp/udp_p2p_client.cpp)

### Compile & Run
```powershell
g++ -std=c++11 cpp/receiver.cpp -o receiver.exe -lws2_32
g++ -std=c++11 cpp/sender.cpp -o sender.exe -lws2_32
# Terminal 1:
.\receiver.exe
# Terminal 2:
.\sender.exe 127.0.0.1 cpp/sample_script.py
```

## Wireshark & Connections Documentation
- [wireshark_analysis.md](wireshark_analysis.md) — UDP datagram structure and captured screenshot.
- [connections_and_setup.md](connections_and_setup.md) — Required components, UDP ports, and setup steps.
- [images/udp_file_wireshark.png](images/udp_file_wireshark.png) — Reference Wireshark packet capture.
