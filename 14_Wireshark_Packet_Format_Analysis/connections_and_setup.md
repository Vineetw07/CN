# Experiment 14: Connections, Required Components & Setup Guide

## 1. Required Components & Software

| Component | Detail | Purpose |
| :--- | :--- | :--- |
| **Wireshark** | Wireshark GUI + `tshark` CLI | Captures live traffic and dissects Ethernet, IPv4, TCP, and UDP headers |
| **Packet Capture Driver** | **Npcap** (with Loopback Support) | Enables capture on Wi-Fi, Ethernet, and `127.0.0.1` loopback interfaces |
| **Traffic Generator** | Browser (`HTTPS`/DNS) or Socket App (Exp 11–13) | Generates real TCP/UDP/Ethernet frames to inspect |

---

## 2. Capture Interfaces & Target Layers

| Capture Scenario | Interface to Select | OSI Layers Dissected | Display Filter |
| :--- | :--- | :--- | :--- |
| **Internet / LAN Traffic** | `Wi-Fi` or `Ethernet` | Ethernet II (L2) + IPv4 (L3) + TCP/UDP (L4) | `tcp` or `udp` |
| **Local Socket Lab Traffic** | `Adapter for loopback traffic capture` | Loopback / IPv4 (L3) + TCP/UDP (L4) | `tcp.port == 5000` / `udp.port == 5001` |

---

## 3. Step-by-Step Capture & Dissection Setup

1. **Launch Wireshark:** Double-click **Wi-Fi** (for full Ethernet II MAC header capture) or **Npcap Loopback Adapter** (for local socket capture).
2. **Generate Traffic:** Open a webpage or run a local TCP/UDP socket program.
3. **Stop Capture & Filter:** Click the red Stop button, then apply `tcp.port == 5000` or `udp` in the filter bar.
4. **Inspect the Three Panes:**
   - **Top (Packet List):** Summary of Time, Source, Destination, Protocol, Length, Info.
   - **Middle (Packet Details):** Expand `Ethernet II`, `Internet Protocol Version 4`, and `Transmission Control Protocol` / `User Datagram Protocol`.
   - **Bottom (Packet Bytes):** Raw hexadecimal and ASCII payload bytes.
