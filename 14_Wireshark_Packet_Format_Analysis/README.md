# Experiment 14: Wireshark Packet Format Analysis (Ethernet, IP, TCP, UDP)

## Objective
Capture live network packets in Wireshark and dissect the exact byte-level header formats of **Ethernet II (Layer 2)**, **IPv4 (Layer 3)**, **TCP (Layer 4)**, and **UDP (Layer 4)**.

## Header Summary
| Layer | Protocol | Header Size | Key Header Fields |
| :---: | :--- | :--- | :--- |
| Layer 2 | **Ethernet II** | `14` bytes | Destination MAC (6B), Source MAC (6B), EtherType (`0x0800`) |
| Layer 3 | **IPv4** | `20–60` bytes | Version, IHL, Total Length, TTL, Protocol (`6`=TCP, `17`=UDP), Src/Dst IP |
| Layer 4 | **TCP** | `20–60` bytes | Src/Dst Port, Seq, Ack, Data Offset, Flags (`SYN/ACK/FIN/PSH`), Window |
| Layer 4 | **UDP** | `8` bytes fixed | Src Port (2B), Dst Port (2B), Length (2B), Checksum (2B) |

## Files in This Experiment
- [wireshark_analysis.md](wireshark_analysis.md) — Layer-by-layer dissection with all 4 Wireshark screenshots.
- [connections_and_setup.md](connections_and_setup.md) — Required software, interface selection, and capture procedure.
- [tshark_filters.txt](tshark_filters.txt) — Copy-pasteable Wireshark display filters and `tshark` CLI commands.
- [images/](images/) — `wireshark_packet_list.png`, `wireshark_tcp_details.png`, `wireshark_udp_details.png`, `packet_format_ethernet_ipv4_tcp_flags_expanded.png`.
