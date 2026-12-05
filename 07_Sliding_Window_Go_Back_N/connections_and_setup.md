# Experiment 7: Connections, Required Components & Setup Guide

## 1. Required Components & Software

| Component | Version / Detail | Purpose |
| :--- | :--- | :--- |
| **Java Development Kit (JDK)** | JDK 8+ (`javac`, `java`) | Compiles & runs `GBNSender.java` and `GBNReceiver.java` |
| **C++ Compiler** | `g++` (C++11 / MinGW) | Compiles & runs console simulator `go_back_n.cpp` |
| **Wireshark + Npcap** | Wireshark with **Npcap Loopback Adapter** | Captures pipelined UDP frames & cumulative ACKs over `127.0.0.1` |

---

## 2. Socket & Network Connections Table

| Node | Role | Protocol | IP Address | Port | Link / Interface |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `GBNSender` | Client / Sender | `UDP` | `127.0.0.1` | Ephemeral (e.g., `58582`) | Npcap Loopback Adapter |
| `GBNReceiver` | Server / Listener | `UDP` | `127.0.0.1` | `9001` | Npcap Loopback Adapter |

---

## 3. Step-by-Step Execution & Wireshark Capture Setup

1. **Start Wireshark Capture:**
   - Launch **Wireshark** and double-click **Adapter for loopback traffic capture**.
   - Apply display filter: `udp.port == 9001` (or `udp.port == 5000` in reference trace).
2. **Compile Java Programs:**
   ```powershell
   javac java/GBNSender.java java/GBNReceiver.java
   ```
3. **Start Receiver (Terminal 1):**
   ```powershell
   java -cp java GBNReceiver
   ```
4. **Start Sender (Terminal 2):**
   ```powershell
   java -cp java GBNSender
   ```
   - Enter bit parameter `i = 2` (Window Size $W = 2^2 - 1 = 3$) and total frames (e.g. `4` or `8`).
5. **Observe in Wireshark:**
   - `W = 3` frames are pipelined without waiting for individual ACKs, and a dropped frame triggers cumulative duplicate ACKs followed by Go-Back-N retransmission from `base`.
