# Experiment 12: TCP Berkeley Sockets — Audio & Video Media Transfer

## Objective
Transfer binary multimedia files (audio `.wav` and video `.mp4`) over TCP sockets in Java on port `5000` with a `READY` / `COMPLETED` handshake and SHA-256 integrity verification, then inspect the TCP stream in Wireshark.

## Java Code
- [Receiver.java](Receiver.java) — Listens on TCP port `5000`, reads filename and byte size, sends `"READY"`, writes `received_<filename>` in 4096-byte chunks while updating SHA-256, prints `"Media received: received_<filename>"` and `"SHA-256 Checksum: <hex>"`, and sends `"COMPLETED"`.
- [Sender.java](Sender.java) — Prompts for Receiver IP (press Enter for `127.0.0.1`) and media file path, sends filename and size, waits for `"READY"`, streams 4096-byte chunks while updating SHA-256, prints `Source SHA-256: <hex>`, and waits for `"COMPLETED"`.
- Sample files included: [sample_audio.wav](sample_audio.wav), [sample_video.mp4](sample_video.mp4)

### How to Run
```powershell
javac -Xlint:all -Werror Receiver.java Sender.java
# Terminal 1 (Receiver):
java Receiver
# Terminal 2 (Sender):
java Sender
# Enter Receiver IP (press Enter for 127.0.0.1):
# Enter audio/video file path (e.g., sample_audio.wav or sample_video.mp4): sample_audio.wav
```
Compare the `Source SHA-256` printed by `Sender` with the `SHA-256 Checksum` printed by `Receiver` to verify an exact bit-for-bit transfer.

---

## Connections, Required Components & Setup

| Component / Node | Role | Protocol | Address : Port | Interface |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Compiles & runs `Receiver` / `Sender` | — | — | Terminal |
| `Receiver` | `ServerSocket(5000)` binary writer + SHA-256 | `TCP` | `0.0.0.0:5000` | Loopback / LAN |
| `Sender` | `Socket(ip, 5000)` 4 KB chunk streamer + SHA-256 | `TCP` | Ephemeral $\rightarrow$ `5000` | Loopback / LAN |
| **Wireshark + Npcap** | Captures binary TCP stream | — | Filter: `tcp.port == 5000` | Loopback / Wi-Fi / Ethernet |

---

## Wireshark Analysis
- **Display Filter:** `tcp.port == 5000`
- **Observation:** Large `[PSH, ACK]` TCP segments carry binary audio/video chunks with receiver ACKs and TCP Window Updates regulating flow control.

![Wireshark Capture - TCP Multimedia Transfer](tcp_media_wireshark.png)
