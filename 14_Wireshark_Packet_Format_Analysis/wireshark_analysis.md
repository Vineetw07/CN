# Experiment 14: Wireshark Packet Format Analysis (Ethernet, IPv4, TCP, UDP)

> For required tools, adapter selection, and capture setup steps, see [connections_and_setup.md](connections_and_setup.md).

---

## 1. Packet List & Multi-Layer Protocol Dissection

![Wireshark Packet List Pane](images/wireshark_packet_list.png)

![Expanded Ethernet II, IPv4, and TCP Header Flags](images/packet_format_ethernet_ipv4_tcp_flags_expanded.png)

---

## 2. TCP Header Dissection Tree

![Wireshark IPv4 and TCP Protocol Details Tree](images/wireshark_tcp_details.png)

### Key Fields Observed
- **Ethernet II (14 Bytes):** Destination MAC (6 B), Source MAC (6 B), EtherType (`0x0800` = IPv4, `0x0806` = ARP).
- **IPv4 Header (20–60 Bytes):** Version (`4`), IHL (`5` $\rightarrow$ `20` bytes), Total Length, Identification, Flags (`DF`), TTL (`128`), Protocol (`6` = TCP, `17` = UDP), Header Checksum, Source IP, Destination IP.
- **TCP Header (20–60 Bytes):** Source/Destination Ports, 32-bit Sequence & Acknowledgment Numbers, Data Offset, Control Flags (`SYN`, `ACK`, `FIN`, `RST`, `PSH`, `URG`), Window Size.

---

## 3. UDP Header Dissection Tree

![Wireshark IPv4 and UDP Protocol Details Tree](images/wireshark_udp_details.png)

### Key Fields Observed
- **UDP Header (8 Bytes Fixed):** Source Port (2 B), Destination Port (2 B), Length (2 B, header + payload), Checksum (2 B), followed immediately by application payload.

---

## 4. Connections & Required Components Summary

- **Required Tools:** Wireshark GUI / `tshark`, Npcap packet capture driver (`Wi-Fi`, `Ethernet`, or `Npcap Loopback Adapter`).
- **Filters:** See [tshark_filters.txt](tshark_filters.txt).
- Full setup instructions are in [connections_and_setup.md](connections_and_setup.md).
