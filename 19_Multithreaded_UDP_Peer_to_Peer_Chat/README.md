# Experiment 19: Multithreaded UDP Peer-to-Peer Chat Application

## Objective
Implement a serverless, full-duplex peer-to-peer chat application over UDP sockets (`SOCK_DGRAM`) using a dedicated background receiver thread (`recvfrom`) and foreground sender thread (`sendto`), and verify datagram exchange in Wireshark.

## C++ Code
- **UDP Peer Application:** [cpp/udp_chat_peer.cpp](cpp/udp_chat_peer.cpp)

### Compile & Run
```powershell
g++ -std=c++11 cpp/udp_chat_peer.cpp -o udp_chat_peer.exe -lws2_32
# Terminal 1:
.\udp_chat_peer.exe Peer1 8888 9999
# Terminal 2:
.\udp_chat_peer.exe Peer2 9999 8888
```

## Wireshark & Connections Documentation
- [wireshark_analysis.md](wireshark_analysis.md) — UDP datagram trace analysis and screenshot.
- [connections_and_setup.md](connections_and_setup.md) — Required components, peer port table, and launch guide.
- [images/udp_chat_wireshark.png](images/udp_chat_wireshark.png) — Reference Wireshark packet capture.
