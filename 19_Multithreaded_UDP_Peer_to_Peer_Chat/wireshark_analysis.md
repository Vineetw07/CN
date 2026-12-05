# Experiment 19: Wireshark Packet Capture & Protocol Trace Analysis

> For software requirements, peer port mappings, and launch commands, see [connections_and_setup.md](connections_and_setup.md).

---

## 1. Wireshark Capture Configuration

- **Capture Interface:** `Adapter for loopback traffic capture`
- **Display Filter:** `udp.port in {8888, 9999}` (or `udp.port == 5001` in reference capture)

---

## 2. Captured Wireshark Trace

![Wireshark Capture - Multithreaded UDP Peer-to-Peer Chat](images/udp_chat_wireshark.png)

---

## 3. Protocol Observations

- **Serverless Peer-to-Peer Datagrams:** Neither peer calls `listen()`, `accept()`, or `connect()`. Every message is sent directly as an independent `UDP` datagram (`sendto()`) and printed asynchronously by the peer's receiver thread (`recvfrom()`).
- **Zero Connection Overhead:** Packets start directly with application payload (no `SYN`/`FIN` handshake packets).

---

## 4. Connections & Required Components Summary

- **Required Tools:** `g++` (`-lws2_32`), Wireshark + Npcap Loopback Adapter.
- **Connection:** Peer1 (`127.0.0.1:8888`) $\leftrightarrow$ Peer2 (`127.0.0.1:9999`) over UDP.
- Full setup instructions are in [connections_and_setup.md](connections_and_setup.md).
