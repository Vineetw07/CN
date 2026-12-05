# Experiment 6: Connections, Required Components & Setup Guide

## 1. Required Components & Software

| Component | Version / Detail | Purpose |
| :--- | :--- | :--- |
| **Java Development Kit (JDK)** | JDK 8+ (`javac`, `java`) | Compiles & runs `OneBitARQSender.java` and `OneBitARQReceiver.java` |
| **C++ Compiler** | `g++` (C++11 / MinGW) | Compiles & runs console simulator `one_bit_arq.cpp` |
| **Wireshark + Npcap** | Wireshark with **Npcap Loopback Adapter** | Captures live UDP frames & ACKs over `127.0.0.1` |

---

## 2. Socket & Network Connections Table

| Node | Role | Protocol | IP Address | Port | Link / Interface |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `OneBitARQSender` | Client / Sender | `UDP` | `127.0.0.1` | Ephemeral (e.g., `54321`) | Npcap Loopback Adapter |
| `OneBitARQReceiver` | Server / Listener | `UDP` | `127.0.0.1` | `9000` | Npcap Loopback Adapter |

> **Wireshark Capture Note:** When testing over two separate PCs on a LAN/Wi-Fi, select the `Ethernet` or `Wi-Fi` adapter and filter `udp.port == 9000` (or `udp.port == 5000` as shown in the reference capture).

---

## 3. Step-by-Step Execution & Wireshark Capture Setup

1. **Start Wireshark Capture:**
   - Open **Wireshark** $\rightarrow$ select **Adapter for loopback traffic capture**.
   - Enter the display filter: `udp.port == 9000` (or `udp.port == 5000`).
2. **Compile Java Programs:**
   ```powershell
   javac java/OneBitARQSender.java java/OneBitARQReceiver.java
   ```
3. **Run Receiver (Terminal 1):**
   ```powershell
   java -cp java OneBitARQReceiver
   ```
4. **Run Sender (Terminal 2):**
   ```powershell
   java -cp java OneBitARQSender
   ```
5. **Run C++ Simulation (Optional Single-Terminal Demo):**
   ```powershell
   g++ -std=c++11 cpp/one_bit_arq.cpp -o one_bit_arq.exe
   .\one_bit_arq.exe
   ```
