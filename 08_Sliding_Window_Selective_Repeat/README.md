# Experiment 8: Sliding Window Protocol — Selective Repeat (SR)

## Objective
Implement the **Selective Repeat (SR)** Sliding Window Protocol with window size $W = 2^{i-1}$, out-of-order receiver buffering, and per-frame selective retransmission over UDP sockets in Java, alongside a C++ simulator and Wireshark trace analysis.

## Theory & Concepts
- **Window Size Formula:** $W = 2^{i-1}$ (for $i = 3 \implies W = 4$) to prevent sequence-number wraparound ambiguity.
- **Receiver Buffering:** $W_r = W$; out-of-order frames within the receive window are buffered and individually acknowledged via **Selective ACKs**.
- **Selective Retransmission:** When a per-frame timer expires, only that missing frame is retransmitted; once received, all consecutive buffered frames are delivered in order to the application layer.

## Java Code
- **SR Sender:** [java/SRSender.java](java/SRSender.java)
- **SR Receiver:** [java/SRReceiver.java](java/SRReceiver.java)

### Compile & Run (Java)
```powershell
javac java/SRSender.java java/SRReceiver.java
# Terminal 1:
java -cp java SRReceiver
# Terminal 2:
java -cp java SRSender
```

## C++ Code
- **Simulator:** [cpp/selective_repeat.cpp](cpp/selective_repeat.cpp)

```powershell
g++ -std=c++11 cpp/selective_repeat.cpp -o selective_repeat.exe
.\selective_repeat.exe
```

## Wireshark & Connections Documentation
- [wireshark_analysis.md](wireshark_analysis.md) — Wireshark filter, trace diagram, and captured screenshot.
- [connections_and_setup.md](connections_and_setup.md) — Required software, UDP port mappings, and setup steps.
- [images/sr_wireshark.png](images/sr_wireshark.png) — Reference Wireshark packet capture.
