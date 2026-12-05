# Experiment 17: Packet Format Analyzer Program (Ethernet, IPv4, TCP, UDP)

## Objective
Implement a raw packet byte-stream decoder in C++ that parses **Ethernet II**, **IPv4**, **TCP**, and **UDP** protocol headers directly from raw frame bytes and displays every header field in human-readable form.

## Theory & Concepts
- **Ethernet II (Offset `0..13`):** 6-byte Destination MAC, 6-byte Source MAC, 2-byte EtherType (`0x0800` for IPv4).
- **IPv4 Header (Offset `14+`):** Version, IHL (`header_bytes = IHL * 4`), Total Length, Identification, Flags (`DF`/`MF`), TTL, Protocol (`6` = TCP, `17` = UDP), Checksum, Source & Destination IP.
- **Transport Header:** Decodes TCP ports, 32-bit Seq/Ack numbers, Data Offset, Control Flags (`SYN`, `ACK`, `FIN`, `RST`, `PSH`), and Window Size; or UDP ports, Length, Checksum, and payload size.

## C++ Code
- [cpp/packet_analyzer.cpp](cpp/packet_analyzer.cpp)

### Compile & Run
```powershell
g++ -std=c++11 cpp/packet_analyzer.cpp -o packet_analyzer.exe
.\packet_analyzer.exe
```

### Sample Output
```text
=== ETHERNET FRAME HEADER ===
Destination MAC : 00:0C:29:4F:8E:35
Source MAC      : 00:50:56:C0:00:08
EtherType       : 0x0800 (IPv4)

=== IPV4 HEADER ===
Version         : 4
Header Length   : 20 bytes (IHL=5)
Protocol        : 6 (TCP)
```
