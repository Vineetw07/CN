# Experiment 13: Wireshark Packet Capture & Protocol Trace Analysis

> For software requirements, socket port mappings, and execution steps, see [connections_and_setup.md](connections_and_setup.md).

---

## 1. Wireshark Capture Configuration

- **Capture Interface:** `Adapter for loopback traffic capture`
- **Display Filter:** `udp.port == 8080` (or `udp.port == 5001` in reference capture)

---

## 2. Captured Wireshark Trace

![Wireshark Capture - UDP Multi-Chunk File Transfer](images/udp_file_wireshark.png)

---

## 3. UDP Framing & Stop-and-Wait ACK Dissection

- **No Handshake Overhead:** Unlike TCP, `SOCK_DGRAM` begins transmitting immediately via `sendto()` / `recvfrom()` with an 8-byte UDP header.
- **Application-Layer Reliability:** Each UDP datagram carries `[filename | sequence_number | chunk_size | is_last | payload]`. `sender.cpp` sets a `2`-second receive timeout (`SO_RCVTIMEO`) and awaits an application `ACK` from `receiver.cpp`, retransmitting on packet loss.

---

## 4. Connections & Required Components Summary

- **Required Tools:** `g++` (`-lws2_32`), Wireshark + Npcap Loopback Adapter.
- **Connection:** UDP Loopback `127.0.0.1:8080` (File Transfer) / `8081` (P2P).
- Full setup instructions are in [connections_and_setup.md](connections_and_setup.md).
