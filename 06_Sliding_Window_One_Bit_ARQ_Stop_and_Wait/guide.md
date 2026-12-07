# Experiment 6: Sliding Window Protocol — One-Bit ARQ (Stop-and-Wait)

## Objective
Implement One-Bit Sliding Window ARQ (Stop-and-Wait) over UDP sockets in Java and inspect alternating sequence numbers (`0, 1, 0, 1...`) and timeout retransmissions in Wireshark.

## Java Code
- [OneBitARQSender.java](OneBitARQSender.java)
- [OneBitARQReceiver.java](OneBitARQReceiver.java)

### Run in VS Code Terminal
```powershell
javac OneBitARQSender.java OneBitARQReceiver.java
# Terminal 1 (Receiver):
java OneBitARQReceiver
# Terminal 2 (Sender):
java OneBitARQSender
```

---

## Connections, Required Components & Setup

| Component / Node | Role | Protocol | Address : Port | Interface |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Compiles & runs Java peers | — | — | VS Code Terminal |
| `OneBitARQReceiver` | UDP Receiver | `UDP` | `127.0.0.1:9000` | Npcap Loopback Adapter |
| `OneBitARQSender` | UDP Sender | `UDP` | Ephemeral $\rightarrow$ `9000` | Npcap Loopback Adapter |
| **Wireshark + Npcap** | Packet capture | — | Filter: `udp.port == 9000` | Adapter for loopback traffic |

---

## Wireshark Analysis
- **Display Filter:** `udp.port == 9000` (or `udp.port == 5000` in reference capture)
- **Window Size:** $W = 2^1 - 1 = 1$. Only one unacknowledged frame is in flight at a time, with sequence bits alternating `0` $\leftrightarrow$ `1`.

![Wireshark Capture - 1-Bit ARQ Stop-and-Wait](one_bit_arq_wireshark.png)
