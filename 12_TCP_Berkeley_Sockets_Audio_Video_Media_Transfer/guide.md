# Experiment 12: TCP Berkeley Sockets — Audio & Video Media Transfer

## Objective
Transfer binary multimedia files (audio `.wav`/`.m4a` and video `.mp4`) reliably over TCP sockets in Java (`DataInputStream` / `DataOutputStream` on port `5000`, following Assignment 12 of the course PDF) and analyze TCP stream segmentation in Wireshark.

## Java Code
- [Receiver.java](Receiver.java) — Listens on TCP port `5000`, reads UTF filename & `long` byte size, and writes `received_<filename>`.
- [Sender.java](Sender.java) — Prompts for receiver IP (`127.0.0.1` for localhost) and audio/video file path, then streams 4096-byte chunks over TCP.
- Sample files included: [sample_audio.wav](sample_audio.wav), [sample_video.mp4](sample_video.mp4)

### Run in VS Code Terminal
```powershell
javac Receiver.java Sender.java
# Terminal 1 (Receiver):
java Receiver
# Terminal 2 (Sender):
java Sender
# Enter receiver IP: 127.0.0.1
# Enter file path: sample_audio.wav  (or sample_video.mp4)
```

---

## Connections, Required Components & Setup

| Component / Node | Role | Protocol | Address : Port | Interface |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Compiles & runs `Receiver` / `Sender` | — | — | VS Code Terminal |
| `Receiver` | `ServerSocket(5000)` binary writer | `TCP` | `0.0.0.0:5000` | Npcap Loopback / LAN |
| `Sender` | `Socket(ip, 5000)` 4 KB chunk streamer | `TCP` | Ephemeral $\rightarrow$ `5000` | Npcap Loopback / LAN |
| **Wireshark + Npcap** | Captures binary TCP stream | — | Filter: `tcp.port == 5000` | Loopback / Wi-Fi / Ethernet |

---

## Wireshark Analysis
- **Display Filter:** `tcp.port == 5000` (or `tcp.port == 3335` in reference capture)
- **Observation:** Large `[PSH, ACK]` TCP segments carry binary audio/video chunks with receiver ACKs and TCP Window Updates regulating flow control.

![Wireshark Capture - TCP Multimedia Transfer](tcp_media_wireshark.png)
