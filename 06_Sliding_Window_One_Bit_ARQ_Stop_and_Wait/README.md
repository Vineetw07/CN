# Experiment 6: Sliding Window Protocol — One-Bit ARQ (Stop-and-Wait)

## Objective
Implement and analyze the **One-Bit Sliding Window ARQ (Stop-and-Wait)** protocol over UDP sockets in Java, simulate frame loss in C++, and verify alternating sequence numbers (`0, 1, 0, 1...`) in Wireshark.

## Theory & Concepts
- **Window Size:** $i = 1 \implies W = 2^1 - 1 = 1$ (at most 1 unacknowledged frame in transit).
- **Sequence Numbers:** Strictly alternate between `0` and `1` so the receiver can distinguish fresh frames from duplicate retransmissions.
- **Timeout Recovery:** If a frame or ACK is lost, the sender timer expires and retransmits the identical frame with the same sequence number.

## Java Code
- **Sender:** [java/OneBitARQSender.java](java/OneBitARQSender.java)
- **Receiver:** [java/OneBitARQReceiver.java](java/OneBitARQReceiver.java)

### Compile & Run (Java)
```powershell
javac java/OneBitARQSender.java java/OneBitARQReceiver.java
# Terminal 1:
java -cp java OneBitARQReceiver
# Terminal 2:
java -cp java OneBitARQSender
```

## C++ Code
- **Simulator:** [cpp/one_bit_arq.cpp](cpp/one_bit_arq.cpp)

```powershell
g++ -std=c++11 cpp/one_bit_arq.cpp -o one_bit_arq.exe
.\one_bit_arq.exe
```

## Wireshark & Connections Documentation
- [wireshark_analysis.md](wireshark_analysis.md) — Wireshark filter, frame flow diagram, and captured screenshot.
- [connections_and_setup.md](connections_and_setup.md) — Required software, UDP port mappings, and capture setup guide.
- [images/one_bit_arq_wireshark.png](images/one_bit_arq_wireshark.png) — Reference Wireshark packet capture.
