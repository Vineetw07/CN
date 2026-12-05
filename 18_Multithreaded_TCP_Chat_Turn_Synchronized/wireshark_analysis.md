# Experiment 18: Wireshark Packet Capture & Protocol Trace Analysis

> For software requirements, multi-client port mappings, and launch steps, see [connections_and_setup.md](connections_and_setup.md).

---

## 1. Wireshark Capture Configuration

- **Capture Interface:** `Adapter for loopback traffic capture`
- **Display Filter:** `tcp.port == 8082` (or `tcp.port == 5000` in reference capture)

---

## 2. Captured Wireshark Traces

![Wireshark Capture - Multithreaded TCP Chat Broadcast Relay](images/tcp_chat_wireshark.png)

![Wireshark Capture - Full Multi-Client TCP Chat Session](images/tcp_chat_full_session_wireshark.png)

---

## 3. Protocol Observations

- **Multiple Ephemeral Connections:** Each connected client establishes its own independent TCP 3-way handshake (`SYN`, `SYN-ACK`, `ACK`) against the server's listening port.
- **Broadcast & Turn-Barrier Payloads:** `[PSH, ACK]` frames carry join announcements, turn-error notifications, and synchronized round broadcasts across distinct client TCP streams (`tcp.stream eq 0`, `1`, `2`).

---

## 4. Connections & Required Components Summary

- **Required Tools:** `g++` (`-lws2_32`), Wireshark + Npcap Loopback Adapter.
- **Connection:** 3 concurrent TCP clients connected to `127.0.0.1:8082` (or `8080` for general broadcast chat).
- Full setup instructions are in [connections_and_setup.md](connections_and_setup.md).
