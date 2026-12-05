# Experiment 12: Wireshark Packet Capture & Protocol Trace Analysis

> For software requirements, port mappings, and SHA-256 verification steps, see [connections_and_setup.md](connections_and_setup.md).

---

## 1. Wireshark Capture Configuration

- **Capture Interface:** `Adapter for loopback traffic capture`
- **Display Filter:** `tcp.port == 8888` (or `tcp.port == 3335` in reference capture)

---

## 2. Captured Wireshark Trace

![Wireshark Capture - TCP High-Throughput Multimedia Streaming](images/tcp_media_wireshark.png)

---

## 3. Stream & Flow Control Dissection

- **Metadata Framing:** Client first transmits `<filename> <byte_size>\n`, waits for server synchronization confirmation, and then streams raw binary bytes opened with `std::ios::binary`.
- **Large TCP Segmentation:** Wireshark displays high-throughput segments (up to `Len=65495` on loopback MSS) with `[PSH, ACK]` flags and TCP Window Updates regulating the receive buffer.
- **Exact Byte-Count Termination:** The server loop stops as soon as `total_received == advertised_size`, avoiding premature EOF or deadlock.

---

## 4. Connections & Required Components Summary

- **Required Tools:** `g++` (`-lws2_32`), Wireshark + Npcap Loopback Adapter, `.wav`/`.mp4` sample files.
- **Connection:** TCP Loopback `127.0.0.1:8888`.
- Full setup instructions are in [connections_and_setup.md](connections_and_setup.md).
