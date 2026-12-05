# Experiment 6: Wireshark Packet Capture & Protocol Trace Analysis

> For full software requirements, socket port mappings, and step-by-step capture instructions, see [connections_and_setup.md](connections_and_setup.md).

---

## 1. Wireshark Capture Configuration

- **Capture Interface:** `Adapter for loopback traffic capture` (Npcap Loopback Adapter)
- **Display Filter:** `udp.port == 9000` (or `udp.port == 5000` in reference capture)

---

## 2. Captured Wireshark Trace

![Wireshark Capture - 1-Bit ARQ Stop-and-Wait UDP Frames](images/one_bit_arq_wireshark.png)

---

## 3. Protocol Flow & Packet Dissection

```text
Sender (Ephemeral Port)                          Receiver (Port 9000)
       |                                                 |
       |------- UDP [SEQ:0 | DATA:frame1] -------------->|  (Accepted)
       |<------ UDP [ACK:0] -----------------------------|  (Seq flips 0 -> 1)
       |                                                 |
       |------- UDP [SEQ:1 | DATA:frame2] -------------->X  [Simulated Drop / Timeout]
       |  [Timeout Expired]                              |
       |------- UDP [SEQ:1 | DATA:frame2] (Retransmit) ->|  (Accepted)
       |<------ UDP [ACK:1] -----------------------------|  (Seq flips 1 -> 0)
```

### Key Observations in Wireshark
1. **Alternating Sequence Bits:** Every transmitted UDP datagram carries sequence bit `0`, then `1`, then `0`, strictly enforcing window size $W = 2^1 - 1 = 1$.
2. **Stop-and-Wait Serialization:** Only one unacknowledged frame is ever on the wire at a time; the next frame is sent only after the corresponding `ACK` datagram arrives.
3. **Timeout Retransmission:** If the receiver drops an ACK (by pressing Enter in `OneBitARQReceiver`), the sender's socket timeout expires and retransmits the exact same frame with the identical sequence bit.

---

## 4. Connections & Required Components Summary

- **Required Tools:** JDK (`javac` / `java`), Wireshark + Npcap Loopback Adapter.
- **Connection:** UDP Loopback `127.0.0.1` on Receiver port `9000`.
- Full setup instructions are in [connections_and_setup.md](connections_and_setup.md).
