# Experiment 17: Packet Format Analyzer (Ethernet, IPv4, TCP, UDP)

## Objective
Decode raw Ethernet II, IPv4, TCP, and UDP packet headers byte-by-byte in Java (`PacketAnalysis.java`) without needing an active server, and cross-check the decoded header fields against Wireshark.

## Java Code
- [PacketAnalysis.java](PacketAnalysis.java) — Standalone offline packet analyzer containing a 62-byte TCP SYN frame (to `93.184.216.34:80`) and a 64-byte UDP DNS query frame (to `8.8.8.8:53`).

### Menu Options
1. Analyze TCP Packet Frame
2. Analyze UDP Packet Frame
3. Analyze Both Packet Frames
4. Exit

### Run in VS Code Terminal
```powershell
javac PacketAnalysis.java
java PacketAnalysis
```

---

## What It Decodes

| Layer | Decoded Fields |
| :--- | :--- |
| **Ethernet II (14 bytes)** | Destination MAC, Source MAC, EtherType (`0x0800` IPv4 / `0x0806` ARP / `0x86DD` IPv6) |
| **IPv4 (20+ bytes)** | Version, Header Length & IHL, Type of Service, Total Length, Identification, Flags (`DF`, `MF`), Fragment Offset, TTL, Protocol (`TCP`/`UDP`/`ICMP`), Header Checksum, Source IP, Destination IP |
| **TCP (20+ bytes)** | Source Port, Destination Port, Sequence Number, Acknowledge Number, Header Length & Offset, Flags (`[ URG ACK PSH RST SYN FIN ]`), Window Size, Checksum, Urgent Pointer, Payload Length |
| **UDP (8 bytes)** | Source Port, Destination Port, Length, Checksum, Payload Length |

---

## Sample Decoded Output

### Option 1: TCP Packet Frame
```text
=== ETHERNET FRAME HEADER ===
Destination MAC : 00:0C:29:4F:8E:35
Source MAC      : 00:50:56:C0:00:08
EtherType       : 0x0800 (IPv4)

=== IPV4 HEADER ===
Version         : 4
Header Length   : 20 bytes (IHL=5)
Type of Service : 0x00
Total Length    : 60 bytes
Identification  : 0x1C6B
Flags           : DF=1, MF=0
Fragment Offset : 0
Time to Live    : 64
Protocol        : 6 (TCP)
Header Checksum : 0x72C2
Source IP       : 192.168.1.105
Destination IP  : 93.184.216.34

=== TCP HEADER ===
Source Port     : 50000
Destination Port: 80
Sequence Number : 1
Acknowledge Num : 0
Header Length   : 28 bytes (Offset=7)
Flags           : [ SYN ]
Window Size     : 64240
Checksum        : 0x2794
Urgent Pointer  : 0
Payload Length  : 12 bytes
```

### Option 2: UDP Packet Frame
```text
=== ETHERNET FRAME HEADER ===
Destination MAC : 00:0C:29:4F:8E:35
Source MAC      : 00:50:56:C0:00:08
EtherType       : 0x0800 (IPv4)

=== IPV4 HEADER ===
Version         : 4
Header Length   : 20 bytes (IHL=5)
Type of Service : 0x00
Total Length    : 46 bytes
Identification  : 0x2D4E
Flags           : DF=0, MF=0
Fragment Offset : 0
Time to Live    : 64
Protocol        : 17 (UDP)
Header Checksum : 0x8E14
Source IP       : 192.168.1.105
Destination IP  : 8.8.8.8

=== UDP HEADER ===
Source Port     : 50176
Destination Port: 53
Length          : 26 bytes
Checksum        : 0xE2C8
Payload Length  : 18 bytes
```

---

## Wireshark Cross-Check
- **Wireshark Filters:** `eth`, `ip`, `tcp`, `udp`, and `tcp.port == 5000`.
- **Cross-Check:** Compare the same Ethernet, IPv4, TCP, and UDP header fields (MACs, IPs, ports, flags, lengths, checksums) in Wireshark's packet details pane.

![Wireshark Capture - TCP Handshake and Teardown on Port 5000](packet_analysis_wireshark.png)
