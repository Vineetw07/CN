# Experiment 8: Connections, Required Components & Setup Guide

## 1. Required Components & Software

| Component | Version / Detail | Purpose |
| :--- | :--- | :--- |
| **Java Development Kit (JDK)** | JDK 8+ (`javac`, `java`) | Compiles & runs `SRSender.java` and `SRReceiver.java` |
| **C++ Compiler** | `g++` (C++11 / MinGW) | Compiles & runs console simulator `selective_repeat.cpp` |
| **Wireshark + Npcap** | Wireshark with **Npcap Loopback Adapter** | Captures selective ACKs & single-frame retransmissions over `127.0.0.1` |

---

## 2. Socket & Network Connections Table

| Node | Role | Protocol | IP Address | Port | Link / Interface |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `SRSender` | Client / Sender | `UDP` | `127.0.0.1` | Ephemeral (e.g., `52103`) | Npcap Loopback Adapter |
| `SRReceiver` | Server / Listener | `UDP` | `127.0.0.1` | `9002` | Npcap Loopback Adapter |

---

## 3. Step-by-Step Execution & Wireshark Capture Setup

1. **Start Wireshark Capture:**
   - Open **Wireshark** $\rightarrow$ select **Adapter for loopback traffic capture**.
   - Set display filter: `udp.port == 9002` (or `udp.port == 5000` in reference capture).
2. **Compile Java Programs:**
   ```powershell
   javac java/SRSender.java java/SRReceiver.java
   ```
3. **Start Receiver (Terminal 1):**
   ```powershell
   java -cp java SRReceiver
   ```
4. **Start Sender (Terminal 2):**
   ```powershell
   java -cp java SRSender
   ```
   - Enter bit parameter `i = 3` (Window Size $W = 2^{3-1} = 4$) and total frames (e.g., `4` or `8`).
5. **Observe in Wireshark:**
   - Out-of-order frames receive individual selective ACKs (`ACK 3`), and upon timeout, **only** the missing frame (`Frame 2`) is retransmitted.
