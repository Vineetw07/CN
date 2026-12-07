# Experiment 13: UDP Berkeley Sockets — Multi-Format File Transfer

## Objective
Implement reliable multi-format file transfer (Script `.py`/`.java`, Text `.txt`, Audio `.wav`/`.mp3`, Video `.mp4`) over connectionless UDP sockets in Java using sequence numbers, Stop-and-Wait ACKs, and `1000 ms` socket timeouts (following Assignment 13 of the course PDF), and capture the datagrams in Wireshark.

## Java Code
- [Receiver.java](Receiver.java) — Listens on UDP port `5000`, reads metadata header (`filename`, `fileSize`), writes in-order chunks (`seq == expectedSeq`), and sends `int` ACK datagrams.
- [Sender.java](Sender.java) — Splits files into `40,000`-byte UDP payloads with sequence headers and retransmits on `SocketTimeoutException` (`setSoTimeout(1000)`).
- Sample file: [sample_script.py](sample_script.py)

### Run in VS Code Terminal
```powershell
javac Receiver.java Sender.java
# Terminal 1 (Receiver):
java Receiver
# Terminal 2 (Sender):
java Sender
# Receiver IP address: 127.0.0.1
# File path: sample_script.py
```

---

## Connections, Required Components & Setup

| Component / Node | Role | Protocol | Address : Port | Interface |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Compiles & runs `Receiver` / `Sender` | — | — | VS Code Terminal |
| `Receiver` | `DatagramSocket(5000)` | `UDP` | `0.0.0.0:5000` | Npcap Loopback / LAN |
| `Sender` | `DatagramSocket()` with `1s` timeout | `UDP` | Ephemeral $\rightarrow$ `5000` | Npcap Loopback / LAN |
| **Wireshark + Npcap** | Captures UDP datagrams & ACKs | — | Filter: `udp.port == 5000` | Loopback / Wi-Fi / Ethernet |

---

## Wireshark Analysis
- **Display Filter:** `udp.port == 5000` (or `udp.port == 5001` in reference capture)
- **Observation:** Connectionless `UDP` datagrams transmit immediately without a handshake, carrying sequence-numbered binary chunks and returning 4-byte ACK datagrams.

![Wireshark Capture - UDP Multi-Format File Transfer](udp_file_wireshark.png)
