# Experiment 7: Sliding Window Protocol — Go-Back-N (GBN)

## Objective
Implement the **Go-Back-N (GBN)** Sliding Window Protocol with dynamic window sizing $W = 2^i - 1$ over UDP sockets in Java, simulate window rollback in C++, and analyze cumulative ACKs and retransmissions in Wireshark.

## Theory & Concepts
- **Sender Window Size:** $W = 2^i - 1$ (where $i$ is the bit parameter, e.g. $i=2 \implies W=3$).
- **Receiver Window Size:** $W_r = 1$ (accepts strictly in-order frames; out-of-order frames are discarded).
- **Cumulative Acknowledgment:** `ACK n` confirms receipt of all frames up to sequence number `n`.
- **Retransmission:** On timeout of the oldest unacknowledged frame (`base`), the sender rolls back and retransmits the entire active window starting from `base`.

## Java Code
This experiment contains **two Java programs** (Sender and Receiver):
- **GBN Sender:** [java/GBNSender.java](java/GBNSender.java)
- **GBN Receiver:** [java/GBNReceiver.java](java/GBNReceiver.java)

### Compile & Run (Java)
```powershell
javac java/GBNSender.java java/GBNReceiver.java
# Terminal 1:
java -cp java GBNReceiver
# Terminal 2:
java -cp java GBNSender
```

## C++ Code
- **Simulator:** [cpp/go_back_n.cpp](cpp/go_back_n.cpp)

```powershell
g++ -std=c++11 cpp/go_back_n.cpp -o go_back_n.exe
.\go_back_n.exe
```

## Wireshark & Connections Documentation
- [wireshark_analysis.md](wireshark_analysis.md) — Wireshark display filter, trace flow, and captured screenshot.
- [connections_and_setup.md](connections_and_setup.md) — Required software, UDP port mappings, and setup steps.
- [images/gbn_wireshark.png](images/gbn_wireshark.png) — Reference Wireshark packet capture.
