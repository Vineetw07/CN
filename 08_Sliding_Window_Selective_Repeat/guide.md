# Experiment 8: Sliding Window Protocol — Selective Repeat (SR)

## Objective
Implement Selective Repeat Sliding Window Protocol ($W = 2^{i-1}$) with out-of-order receiver buffering and single-frame selective retransmission over UDP sockets in Java.

## Java Code
- [SRSender.java](SRSender.java)
- [SRReceiver.java](SRReceiver.java)

### Run in VS Code Terminal
```powershell
javac SRSender.java SRReceiver.java
# Terminal 1 (Receiver):
java SRReceiver
# Terminal 2 (Sender):
java SRSender
```

---

## Connections, Required Components & Setup

| Component / Node | Role | Protocol | Address : Port | Interface |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Compiles & runs Java peers | — | — | VS Code Terminal |
| `SRReceiver` | UDP Receiver ($W_r = W$) | `UDP` | `127.0.0.1:9002` | Npcap Loopback Adapter |
| `SRSender` | UDP Sender ($W = 2^{i-1}$) | `UDP` | Ephemeral $\rightarrow$ `9002` | Npcap Loopback Adapter |
| **Wireshark + Npcap** | Packet capture | — | Filter: `udp.port == 9002` | Adapter for loopback traffic |

---

## Wireshark Analysis
- **Display Filter:** `udp.port == 9002` (or `udp.port == 5000` in reference capture)
- **Protocol Behavior:** Out-of-order frames are buffered and receive individual selective ACKs (`ACK 3`), and only the single timed-out frame (`Frame 2`) is retransmitted.

![Wireshark Capture - Selective Repeat UDP Stream](sr_wireshark.png)
