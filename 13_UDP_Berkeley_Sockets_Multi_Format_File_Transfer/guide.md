# Experiment 13: UDP Berkeley Sockets — Multi-Format File Transfer

## Objective
Transfer multiple file formats (Script `.py`, Text `.txt`, Audio `.wav`, Video `.mp4`) reliably over connectionless UDP sockets in Java on port `5000` using Stop-and-Wait ACKs and packet sequence numbers, and observe the datagrams in Wireshark.

## Java Code
- [Receiver.java](Receiver.java) — Listens on UDP port `5000` in a continuous loop (`Waiting for next file...`). Opens `received_<filename>` on packet `1`, writes chunks in order (`seq == expectedSeq`), resends ACKs for duplicate packets, closes the file on `isLast`, and resets `expectedSeq = 1` for the next file.
- [Sender.java](Sender.java) — Reads a file in `1024`-byte chunks (`seq` starting at `1`, handles `0`-byte files too). Every packet carries `[filename, seq, isLast, len, data]` and waits up to `10` retries (`2000 ms` timeout) for a matching ACK. Accepts CLI arguments (`java Sender <ip> <file>`) or interactive prompts.
- Sample file: [sample_script.py](sample_script.py)

### Run in VS Code Terminal
```powershell
javac Receiver.java Sender.java

# Terminal 1 (Receiver):
java Receiver

# Terminal 2 (Sender — interactive):
java Sender
# Receiver IP (Enter for 127.0.0.1): 127.0.0.1
# File path: sample_script.py

# Or pass IP and file directly as arguments:
java Sender 127.0.0.1 sample_script.py
```

---

## Connections, Required Components & Setup

| Component / Node | Role | Protocol | Address : Port | Interface |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Compiles & runs `Receiver` / `Sender` | — | — | VS Code Terminal |
| `Receiver` | `DatagramSocket(5000)` loop | `UDP` | `0.0.0.0:5000` | Npcap Loopback / LAN |
| `Sender` | `DatagramSocket()` with `2s` timeout | `UDP` | Ephemeral $\rightarrow$ `5000` | Npcap Loopback / LAN |
| **Wireshark + Npcap** | Captures UDP datagrams & ACKs | — | Filter: `udp.port == 5000` | Loopback / Wi-Fi / Ethernet |

---

## Wireshark Analysis
- **Display Filter:** `udp.port == 5000` (or `udp.port == 5001` in reference capture)
- **Observation:** Connectionless `UDP` datagrams transmit immediately without a handshake, carrying `1024`-byte data chunks with sequence headers and returning `4`-byte ACK datagrams.

![Wireshark Capture - UDP Multi-Format File Transfer](udp_file_wireshark.png)
