# Experiment 11: TCP Berkeley Sockets — Hello (P2P Q&A), File Transfer & Calculator

## Objective
Implement four TCP client-server applications in Java on port `5000`:
1. **P2P Question-and-Answer Chat** (`HelloServer.java`, `HelloClient.java`)
2. **File Transfer with Handshake** (`FileReceiver.java`, `FileSender.java`)
3. **Arithmetic Calculator** (`ArithServer.java`, `ArithClient.java`)
4. **Trigonometric Calculator** (`TrigServer.java`, `TrigClient.java`)

and inspect TCP streams on port `5000` using Wireshark.

---

## Java Programs & How to Run

> For every client below, press **Enter** at `Enter Server IP (press Enter for 127.0.0.1):` to connect to `127.0.0.1` on the same PC, or type the Server's LAN IP.

### Part A: P2P Question-and-Answer (`HelloServer` & `HelloClient`)
- [HelloServer.java](HelloServer.java) & [HelloClient.java](HelloClient.java)
- **Client prompt:** `Client: Enter question or greeting (or exit): `
- **Server replies to:**
  - `"What is DNS?"`, `"What is TCP?"`, `"What is UDP?"`, `"Who are you?"`
  - `"Calculate <a> <op> <b>"` (`+`, `-`, `*`, `/`)
  - Greetings containing `"hello"` or `"hi"`
  - Any other message: `"Server received: <query>"`
  - Type `"exit"` to close cleanly.
```powershell
javac -Xlint:all -Werror HelloServer.java HelloClient.java
# Terminal 1: java HelloServer
# Terminal 2: java HelloClient
```

### Part B: File Transfer (`FileReceiver` & `FileSender`)
- [FileReceiver.java](FileReceiver.java) & [FileSender.java](FileSender.java) (sample file: [sample_file.txt](sample_file.txt))
- **Handshake:** Sender sends file type (`text`/`binary`), filename, and size $\rightarrow$ Receiver replies `"OK"` $\rightarrow$ Sender streams 4096-byte chunks $\rightarrow$ Receiver saves `received_<filename>` and replies `"File transfer complete! Received N bytes."`.
```powershell
javac -Xlint:all -Werror FileReceiver.java FileSender.java
# Terminal 1: java FileReceiver
# Terminal 2: java FileSender   (press Enter for IP, then enter: sample_file.txt)
```

### Part C: Arithmetic Calculator (`ArithServer` & `ArithClient`)
- [ArithServer.java](ArithServer.java) & [ArithClient.java](ArithClient.java)
- Supports `+`, `-`, `*`, `/`, `%`, `^` with divide/modulo-by-zero checks and safe handling of invalid numbers.
- Loops until you type `"exit"`.
- **Example input:** `12 + 5`, `10 / 0`, `2 ^ 8`, `exit`
```powershell
javac -Xlint:all -Werror ArithServer.java ArithClient.java
# Terminal 1: java ArithServer
# Terminal 2: java ArithClient
```

### Part D: Trigonometric Calculator (`TrigServer` & `TrigClient`)
- [TrigServer.java](TrigServer.java) & [TrigClient.java](TrigClient.java)
- Supports `sin`, `cos`, `tan`, `asin`, `acos`, `atan` with unit `deg` or `rad`.
- Checks `tan(90 deg)` (undefined) and `asin`/`acos` domain `[-1, 1]`.
- Loops until you type `"exit"`.
- **Example input:** `sin 30 deg`, `tan 90 deg`, `asin 0.5 deg`, `cos 0 rad`, `exit`
```powershell
javac -Xlint:all -Werror TrigServer.java TrigClient.java
# Terminal 1: java TrigServer
# Terminal 2: java TrigClient
```

---

## Connections, Required Components & Setup

| Component / Node | Role | Protocol | Address : Port | Interface |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Compiles & runs all 8 Java classes | — | — | Terminal |
| **TCP Server / Receiver** | `ServerSocket(5000)` passive listener | `TCP` | `0.0.0.0:5000` | Loopback / LAN |
| **TCP Client / Sender** | `Socket(ip, 5000)` active peer | `TCP` | Ephemeral $\rightarrow$ `5000` | Loopback / LAN |
| **Wireshark + Npcap** | Captures 3-way handshake & payloads | — | Filter: `tcp.port == 5000` | Loopback / Wi-Fi / Ethernet |

---

## Wireshark Analysis
- **Display Filter:** `tcp.port == 5000`
- **Observed Phases:** 3-way handshake (`SYN`, `SYN-ACK`, `ACK`) $\rightarrow$ `[PSH, ACK]` payload exchange $\rightarrow$ 4-way `FIN` teardown.

![Wireshark Capture - TCP Hello and File Transfer Stream](tcp_hello_wireshark.png)

![Wireshark Capture - TCP Calculator RPC Request and Response](tcp_calc_wireshark.png)
