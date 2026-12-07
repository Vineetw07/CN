# Experiment 11: TCP Berkeley Sockets — Hello, File Transfer & Calculator

## Objective
Implement TCP Berkeley Socket client-server applications in Java (following Assignments 10 & 11 of the course PDF) for:
1. **Say Hello to Each Other** (`HelloServer.java`, `HelloClient.java`)
2. **File Transfer** (`FileReceiver.java`, `FileSender.java`)
3. **Arithmetic Calculator** (`ArithServer.java`, `ArithClient.java`)
4. **Trigonometric Calculator** (`TrigServer.java`, `TrigClient.java`)

and inspect TCP streams on port `5000` using Wireshark.

---

## Java Code

### Part A: Say Hello to Each Other
- [HelloServer.java](HelloServer.java) & [HelloClient.java](HelloClient.java)
```powershell
javac HelloServer.java HelloClient.java
# Terminal 1: java HelloServer
# Terminal 2: java HelloClient
```

### Part B: File Transfer
- [FileReceiver.java](FileReceiver.java) & [FileSender.java](FileSender.java) (sample file: [sample_file.txt](sample_file.txt))
```powershell
javac FileReceiver.java FileSender.java
# Terminal 1: java FileReceiver
# Terminal 2: java FileSender   (enter path: sample_file.txt)
```

### Part C: Arithmetic Calculator (`+`, `-`, `*`, `/`)
- [ArithServer.java](ArithServer.java) & [ArithClient.java](ArithClient.java)
```powershell
javac ArithServer.java ArithClient.java
# Terminal 1: java ArithServer
# Terminal 2: java ArithClient
```

### Part D: Trigonometric Calculator (`sin`, `cos`, `tan` in degrees)
- [TrigServer.java](TrigServer.java) & [TrigClient.java](TrigClient.java)
```powershell
javac TrigServer.java TrigClient.java
# Terminal 1: java TrigServer
# Terminal 2: java TrigClient
```

---

## Connections, Required Components & Setup

| Component / Node | Role | Protocol | Address : Port | Interface |
| :--- | :--- | :--- | :--- | :--- |
| **JDK 8+** | Compiles & runs all 8 Java classes | — | — | VS Code Terminal |
| **TCP Server / Receiver** | `ServerSocket(5000)` passive listener | `TCP` | `0.0.0.0:5000` | Npcap Loopback / LAN |
| **TCP Client / Sender** | `Socket("localhost", 5000)` active peer | `TCP` | Ephemeral $\rightarrow$ `5000` | Npcap Loopback / LAN |
| **Wireshark + Npcap** | Captures 3-way handshake & payloads | — | Filter: `tcp.port == 5000` | Loopback / Wi-Fi / Ethernet |

---

## Wireshark Analysis
- **Display Filter:** `tcp.port == 5000` (or `tcp.port in {3333, 3334}` in reference captures)
- **Observed Phases:** 3-way handshake (`SYN`, `SYN-ACK`, `ACK`) $\rightarrow$ `[PSH, ACK]` payload exchange $\rightarrow$ 4-way `FIN` teardown.

![Wireshark Capture - TCP Hello and File Transfer Stream](tcp_hello_wireshark.png)

![Wireshark Capture - TCP Calculator RPC Request and Response](tcp_calc_wireshark.png)
