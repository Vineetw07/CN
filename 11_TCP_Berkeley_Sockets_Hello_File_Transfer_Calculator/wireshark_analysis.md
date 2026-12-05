# Experiment 11: Wireshark Packet Capture & Protocol Trace Analysis

> For software requirements, socket topologies, and step-by-step capture instructions, see [connections_and_setup.md](connections_and_setup.md).

---

## 1. Wireshark Display Filters

| Goal | Display Filter |
| :--- | :--- |
| Capture all socket traffic on port `8080` | `tcp.port == 8080` |
| Isolate TCP 3-way handshake | `tcp.flags.syn == 1` |
| Isolate data payload frames only | `tcp.port == 8080 && tcp.len > 0` |
| Isolate connection teardown (`FIN`) | `tcp.flags.fin == 1` |
| Follow full stream | Right-click packet $\rightarrow$ **Follow $\rightarrow$ TCP Stream** |

---

## 2. Captured Wireshark Traces

![Wireshark Capture - TCP Hello and File Transfer Stream](images/tcp_hello_wireshark.png)

![Wireshark Capture - TCP Calculator RPC Request and Response](images/tcp_calc_wireshark.png)

---

## 3. Berkeley Socket State Machine & Packet Dissection

```text
Server (Peer 1 - Port 8080)                      Client (Peer 2 - Dynamic Port)
  socket() -> bind() -> listen()                   socket() -> connect()
       |<----------- 1. [SYN] Seq=0 --------------------|
       |------------ 2. [SYN, ACK] Seq=0, Ack=1 ------->|
       |<----------- 3. [ACK] Seq=1, Ack=1 -------------|  [ESTABLISHED]
       |                                                |
       |<----------- [PSH, ACK] "HELLO ..." ------------|  (Say Hello)
       |------------ [PSH, ACK] "HELLO_ACK..." -------->|
       |<----------- [PSH, ACK] "CALC_ARITH + 25 17" ---|  (Calculator RPC)
       |------------ [PSH, ACK] "RESULT: 42" ---------->|
       |<----------- [FIN, ACK] ------------------------|  (closesocket())
       |------------ [ACK] / [FIN, ACK] --------------->|
       |<----------- [ACK] -----------------------------|  [CLOSED]
```

---

## 4. Connections & Required Components Summary

- **Required Tools:** `g++` (`-lws2_32` Winsock2), Wireshark + Npcap Loopback Adapter.
- **Connection:** TCP Loopback `127.0.0.1:8080` (or LAN/Wi-Fi IP on port `8080`).
- Full setup instructions are in [connections_and_setup.md](connections_and_setup.md).
