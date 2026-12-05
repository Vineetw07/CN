# Experiment 8: Wireshark Packet Capture & Protocol Trace Analysis

> For software requirements, socket port mappings, and capture setup steps, see [connections_and_setup.md](connections_and_setup.md).

---

## 1. Wireshark Capture Configuration

- **Capture Interface:** `Adapter for loopback traffic capture` (Npcap Loopback Adapter)
- **Display Filter:** `udp.port == 9002` (or `udp.port == 5000` in reference capture)

---

## 2. Captured Wireshark Trace

![Wireshark Capture - Selective Repeat UDP Frames and Selective ACKs](images/sr_wireshark.png)

---

## 3. Protocol Flow & Packet Dissection ($i = 3 \implies W = 2^{3-1} = 4$)

```text
Sender (Window [0..3])                           Receiver (Buffer Window: 4)
       |                                                 |
       |------- UDP [SEQ:0 | DATA:frame1] -------------->|  (Delivered -> ACK 0)
       |------- UDP [SEQ:1 | DATA:frame2] -------------->|  (Delivered -> ACK 1)
       |------- UDP [SEQ:2 | DATA:frame3] -------------->X  [Simulated Drop]
       |------- UDP [SEQ:3 | DATA:frame4] -------------->|  (Out-of-order BUFFERED!)
       |<------ UDP [ACK:3] (Selective ACK) -------------|
       |                                                 |
       |  *** PER-FRAME TIMEOUT: Only Frame 2 Expired ***|
       |  >>> Selective Retransmission: ONLY Frame 2     |
       |------- UDP [SEQ:2 | DATA:frame3] -------------->|  (Buffered -> ACK 2)
       |<------ UDP [ACK:2] -----------------------------|  [Delivers Frames 2 & 3!]
```

### Key Observations in Wireshark
1. **Individual Selective ACKs:** `SRReceiver` buffers Frame 3 even though Frame 2 is missing, sending `ACK 3`.
2. **Targeted Retransmission:** Unlike Go-Back-N, only the single timed-out datagram (`Frame 2`) is retransmitted on the wire.

---

## 4. Connections & Required Components Summary

- **Required Tools:** JDK (`javac` / `java`), Wireshark + Npcap Loopback Adapter.
- **Connection:** UDP Loopback `127.0.0.1` on Receiver port `9002`.
- Full setup instructions are in [connections_and_setup.md](connections_and_setup.md).
