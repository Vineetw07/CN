# Computer Networks Laboratory (Experiments 1 – 19)

Comprehensive repository of all 19 Computer Networks Laboratory experiments covering Physical/Data-Link encoding, Error Control, Sliding Window ARQ protocols, Cisco Packet Tracer routing/switching/subnetting topologies, Berkeley TCP/UDP Socket Programming, DNS/Raw Packet Analysis, and Wireshark packet dissection.

---

## Experiment Index

| Exp # | Experiment Folder | Topics & Stack |
| :---: | :--- | :--- |
| 01 | [01_Line_Coding_Schemes](01_Line_Coding_Schemes/) | Unipolar NRZ, Polar NRZ-L/I, Bipolar AMI, Manchester, Differential Manchester (`C++11`) |
| 02 | [02_Small_Computer_Network_Setup_and_Diagnostics](02_Small_Computer_Network_Setup_and_Diagnostics/) | Wired/Wireless LAN, `ipconfig`, `ping`, `arp`, `netstat`, `tracert`, `nslookup` (`Cisco PT / CLI`) |
| 03 | [03_Switch_and_Router_Configuration_and_Port_Assignment](03_Switch_and_Router_Configuration_and_Port_Assignment/) | Cisco 2960 Switch & 1941 Router IOS CLI, VLAN Access/Trunk Ports (`Cisco PT / IOS`) |
| 04 | [04_Error_Detection_and_Correction_Hamming_Code](04_Error_Detection_and_Correction_Hamming_Code/) | Hamming (12, 8) Single-Bit Error Detection & Correction (`C++11`) |
| 05 | [05_Error_Detection_Cyclic_Redundancy_Check_CRC](05_Error_Detection_Cyclic_Redundancy_Check_CRC/) | CRC-16-CCITT Modulo-2 Polynomial Division (`C++11`) |
| 06 | [06_Sliding_Window_One_Bit_ARQ_Stop_and_Wait](06_Sliding_Window_One_Bit_ARQ_Stop_and_Wait/) | One-Bit Stop-and-Wait ARQ (`Java Sender/Receiver`, `C++`, `Wireshark`) |
| 07 | [07_Sliding_Window_Go_Back_N](07_Sliding_Window_Go_Back_N/) | Go-Back-N Sliding Window $W = 2^i - 1$ (`Java Sender/Receiver`, `C++`, `Wireshark`) |
| 08 | [08_Sliding_Window_Selective_Repeat](08_Sliding_Window_Selective_Repeat/) | Selective Repeat $W = 2^{i-1}$ (`Java Sender/Receiver`, `C++`, `Wireshark`) |
| 09 | [09_Dynamic_Routing_Single_Area_OSPFv2](09_Dynamic_Routing_Single_Area_OSPFv2/) | Single-Area OSPFv2 Area 0, `.pkt` Topology, Dijkstra Cost Calc (`Cisco IOS`, `C++`) |
| 10 | [10_Dynamic_Routing_RIPv2_and_OSPF_Redistribution](10_Dynamic_Routing_RIPv2_and_OSPF_Redistribution/) | RIPv2 Ring, ASBR OSPF–RIP Mutual Redistribution, Bellman-Ford Calc (`Cisco IOS`, `C++`) |
| 11 | [11_TCP_Berkeley_Sockets_Hello_File_Transfer_Calculator](11_TCP_Berkeley_Sockets_Hello_File_Transfer_Calculator/) | TCP Hello, File Transfer, Arithmetic & Trig Calculator (`C++ Winsock2`, `Wireshark`) |
| 12 | [12_TCP_Berkeley_Sockets_Audio_Video_Media_Transfer](12_TCP_Berkeley_Sockets_Audio_Video_Media_Transfer/) | Binary `.wav`/`.mp4` Multimedia Streaming over TCP (`C++ Winsock2`, `Wireshark`) |
| 13 | [13_UDP_Berkeley_Sockets_Multi_Format_File_Transfer](13_UDP_Berkeley_Sockets_Multi_Format_File_Transfer/) | Reliable Framed UDP File Transfer & P2P Q&A (`C++ Winsock2`, `Wireshark`) |
| 14 | [14_Wireshark_Packet_Format_Analysis](14_Wireshark_Packet_Format_Analysis/) | Ethernet II, IPv4, TCP & UDP Header Dissection & TShark Filters (`Wireshark`) |
| 15 | [15_Subnetting_and_IP_Addressing_Cisco_Packet_Tracer](15_Subnetting_and_IP_Addressing_Cisco_Packet_Tracer/) | `/26` CIDR Subnetting, Dual-Router & Router-on-a-Stick (`Cisco PT / IOS`) |
| 16 | [16_DNS_Lookup_Hostname_and_IP_Resolution](16_DNS_Lookup_Hostname_and_IP_Resolution/) | Forward & Reverse DNS Lookup via `getaddrinfo` / `getnameinfo` (`C++ Winsock2`) |
| 17 | [17_Packet_Format_Analyzer_Ethernet_IPv4_TCP_UDP](17_Packet_Format_Analyzer_Ethernet_IPv4_TCP_UDP/) | Raw Packet Byte-Stream Header Decoder (`C++11`) |
| 18 | [18_Multithreaded_TCP_Chat_Turn_Synchronized](18_Multithreaded_TCP_Chat_Turn_Synchronized/) | Multithreaded TCP Chat & 3-Client Turn-Synchronized Barrier (`C++ Winsock2`, `Wireshark`) |
| 19 | [19_Multithreaded_UDP_Peer_to_Peer_Chat](19_Multithreaded_UDP_Peer_to_Peer_Chat/) | Full-Duplex Multithreaded UDP P2P Chat (`C++ Winsock2`, `Wireshark`) |

---

## Folder Structure Convention

Inside each experiment folder:
- `cpp/` and/or `java/` — Complete source code for that experiment.
- `images/` — Cisco Packet Tracer topology/CLI screenshots or Wireshark packet captures.
- `cisco_configurations.md` & `*.txt` — Explained, aligned, copy-pasteable Cisco IOS / CLI configurations (for Packet Tracer experiments).
- `wireshark_analysis.md` — Display filters, protocol flow diagrams, and packet dissection (for Wireshark experiments).
- `connections_and_setup.md` — Dedicated file detailing required components, port-to-port wiring/socket tables, IP addressing, and step-by-step setup instructions.
