# Experiment 7: Sliding Window Protocol — Go-Back-N (GBN)

## Objective
Implement Go-Back-N Sliding Window Protocol ($W = 2^i - 1$) over UDP sockets in Java and inspect pipelined frames, out-of-order discards, and cumulative ACKs in Wireshark.

## Java Code
This experiment includes **two Java files** (Sender and Receiver):
- [GBNSender.java](GBNSender.java)
- [GBNReceiver.java](GBNReceiver.java)

### Run in VS Code Terminal
```powershell
javac GBNSender.java GBNReceiver.java
# Terminal 1 (Receiver):
java GBNReceiver
# Terminal 2 (Sender):
java GBNSender
```

---

## Connections, Required Components & Setup

| Component / Node | Role | Protocol | Address : Port | Interface |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Compiles & runs Java peers | — | — | VS Code Terminal |
| `GBNReceiver` | UDP Receiver ($W_r = 1$) | `UDP` | `127.0.0.1:9001` | Npcap Loopback Adapter |
| `GBNSender` | UDP Sender ($W = 2^i - 1$) | `UDP` | Ephemeral $\rightarrow$ `9001` | Npcap Loopback Adapter |
| **Wireshark + Npcap** | Packet capture | — | Filter: `udp.port == 9001` | Adapter for loopback traffic |

---

## Wireshark Analysis
- **Display Filter:** `udp.port == 9001` (or `udp.port == 5000` in reference capture)
- **Protocol Behavior:** Up to $W = 2^i - 1$ frames are sent back-to-back. Out-of-order arrivals are discarded and trigger duplicate cumulative ACKs until sender timeout rolls back and retransmits the window from `base`.

![Wireshark Capture - Go-Back-N UDP Stream](gbn_wireshark.png)
