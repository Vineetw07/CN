# Experiment 7: Wireshark Packet Capture & Protocol Trace Analysis

> For software requirements, socket port mappings, and capture setup steps, see [connections_and_setup.md](connections_and_setup.md).

---

## 1. Wireshark Capture Configuration

- **Capture Interface:** `Adapter for loopback traffic capture` (Npcap Loopback Adapter)
- **Display Filter:** `udp.port == 9001` (or `udp.port == 5000` in reference capture)

---

## 2. Captured Wireshark Trace

![Wireshark Capture - Go-Back-N UDP Stream and Cumulative ACKs](images/gbn_wireshark.png)

---

## 3. Protocol Flow & Packet Dissection ($i = 2 \implies W = 2^2 - 1 = 3$)

```text
Sender (Window [0..2])                           Receiver (Expected: 0)
       |                                                 |
       |------- UDP [SEQ:0 | DATA:frame1] -------------->|  (In-order -> ACK 0)
       |------- UDP [SEQ:1 | DATA:frame2] -------------->|  (In-order -> ACK 1)
       |------- UDP [SEQ:2 | DATA:frame3] -------------->X  [Simulated Drop]
       |<------ UDP [ACK:0] -----------------------------|
       |<------ UDP [ACK:1] -----------------------------|
       |------- UDP [SEQ:3 | DATA:frame4] -------------->|  (Out-of-order -> DISCARDED)
       |<------ UDP [ACK:1] (Duplicate Cumulative ACK) --|
       |                                                 |
       |  *** TIMEOUT EXPIRED for Base 2 (2500 ms) ***   |
       |  >>> Go-Back-N: Retransmit Window [2..3]        |
       |------- UDP [SEQ:2 | DATA:frame3] -------------->|  (Accepted -> ACK 2)
       |------- UDP [SEQ:3 | DATA:frame4] -------------->|  (Accepted -> ACK 3)
```

### Key Observations in Wireshark
1. **Pipelined Flight Window:** Up to $W = 2^i - 1$ sequential UDP datagrams are transmitted back-to-back before awaiting ACKs.
2. **Out-of-Order Discard & Duplicate Cumulative ACKs:** When Frame 2 drops, Frame 3 is discarded by `GBNReceiver`, which resends `ACK 1`.
3. **Go-Back-N Rollback:** Upon timeout, `GBNSender` rolls back to `base = 2` and retransmits both Frame 2 and Frame 3.

---

## 4. Connections & Required Components Summary

- **Required Tools:** JDK (`javac` / `java`), Wireshark + Npcap Loopback Adapter.
- **Connection:** UDP Loopback `127.0.0.1` on Receiver port `9001`.
- Full setup instructions are in [connections_and_setup.md](connections_and_setup.md).
