# Experiment 9: Connections, Required Components & Setup Guide

## 1. Required Components

### Cisco Packet Tracer Simulation
| Component | Packet Tracer Model | Quantity | Role in Topology |
| :--- | :--- | :---: | :--- |
| **Routers** | `2911` (or `2811`/`1941` with WIC-2T) — `R1`, `R2`, `R3` | 3 | OSPFv2 Area 0 triangle routers running Dijkstra SPF |
| **End Hosts (PCs)** | `PC-PT` (`PC1`, `PC2`) | 2 | Source and destination hosts verifying end-to-end routing |
| **Packet Sniffer** *(Optional)* | `Sniffer` (`Sniffer0`) | 1 | In-line sniffer capturing OSPF Hello/LSA & ICMP PDUs on `R1`–`R3` |
| **Cables** | Copper Cross-Over / Serial DCE-DTE | 3–5 | Connects router-to-router and router-to-PC interfaces |

### C++ OSPF Dijkstra Cost Calculator
- C++11 compiler (`g++`) to compile [cpp/ospf_cost_calc.cpp](cpp/ospf_cost_calc.cpp)

---

## 2. Port-to-Port Connections Table

### A. 2911 GigabitEthernet Triangle Topology (Topology PNGs)
| Source Device | Source Port | Cable Type | Destination Device | Destination Port | Link / Role |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `PC1` | `FastEthernet0` | Copper Cross-Over | `R1` | `GigabitEthernet0/0` | LAN 1 (`192.168.1.0/24`) |
| `R1` | `GigabitEthernet0/1` | Copper Cross-Over | `R2` | `GigabitEthernet0/0` | Inter-router link `R1–R2` |
| `R2` | `GigabitEthernet0/1` | Copper Cross-Over | `R3` | `GigabitEthernet0/1` | Inter-router link `R2–R3` |
| `R1` | `GigabitEthernet0/2` | Copper Cross-Over | `R3` | `GigabitEthernet0/2` | Direct link `R1–R3` *(or via `Sniffer0`)* |
| `R3` | `GigabitEthernet0/0` | Copper Cross-Over | `PC2` | `FastEthernet0` | LAN 3 (`192.168.3.0/24`) |

> **Sniffer Placement (`ospf_sniffer_topology.png`):** Insert `Sniffer0` in-line between `R1` and `R3`: `R1 Gig0/2` $\leftrightarrow$ `Sniffer0 Eth0` and `Sniffer0 Eth1` $\leftrightarrow$ `R3 Gig0/2` using Copper Straight-Through cables.

### B. Serial WAN Configuration (`ospf_cisco_config.txt` / `ass9_ospf.pkt`)
| Source Device | Source Port | Cable Type | Destination Device | Destination Port | Subnet |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `R1` | `Serial0/0/0` (DCE) | Serial DCE | `R2` | `Serial0/0/0` (DTE) | `10.0.12.0/30` |
| `R1` | `Serial0/0/1` (DCE) | Serial DCE | `R3` | `Serial0/0/0` (DTE) | `10.0.13.0/30` |
| `R2` | `Serial0/0/1` (DCE) | Serial DCE | `R3` | `Serial0/0/1` (DTE) | `10.0.23.0/30` |

---

## 3. IP Addressing Table

| Device | Interface | IPv4 Address | Subnet Mask | OSPF Wildcard | Area |
| :--- | :--- | :--- | :--- | :--- | :---: |
| `R1` | `Fa0/0` (or `Gig0/0`) | `192.168.1.1` | `255.255.255.0` | `0.0.0.255` | `0` |
| `R1` | `Se0/0/0` | `10.0.12.1` | `255.255.255.252` | `0.0.0.3` | `0` |
| `R1` | `Se0/0/1` | `10.0.13.1` | `255.255.255.252` | `0.0.0.3` | `0` |
| `R2` | `Fa0/0` | `192.168.2.1` | `255.255.255.0` | `0.0.0.255` | `0` |
| `R2` | `Se0/0/0` | `10.0.12.2` | `255.255.255.252` | `0.0.0.3` | `0` |
| `R2` | `Se0/0/1` | `10.0.23.1` | `255.255.255.252` | `0.0.0.3` | `0` |
| `R3` | `Fa0/0` (or `Gig0/0`) | `192.168.3.1` | `255.255.255.0` | `0.0.0.255` | `0` |
| `R3` | `Se0/0/0` | `10.0.13.2` | `255.255.255.252` | `0.0.0.3` | `0` |
| `R3` | `Se0/0/1` | `10.0.23.2` | `255.255.255.252` | `0.0.0.3` | `0` |
| `PC1` | `FastEthernet0` | `192.168.1.10` | `255.255.255.0` | GW: `192.168.1.1` | — |
| `PC2` | `FastEthernet0` | `192.168.3.10` | `255.255.255.0` | GW: `192.168.3.1` | — |

---

## 4. Step-by-Step Setup Instructions

1. Open [packet_tracer/ass9_ospf.pkt](packet_tracer/ass9_ospf.pkt) in Cisco Packet Tracer **or** build the triangle topology above.
2. Paste the `R1`, `R2`, and `R3` configuration blocks from [ospf_cisco_config.txt](ospf_cisco_config.txt) into each router's IOS CLI.
3. Wait ~30 seconds (or Fast Forward Time) for OSPF Hello timers and DR/BDR elections to converge to `FULL`.
4. Run `show ip ospf neighbor` and `show ip route ospf` on `R1`, then test PDU/ICMP delivery from `PC1` to `PC2`.
5. Optionally insert `Sniffer0` between `R1` and `R3` to inspect live OSPF Hello (`224.0.0.5`) and ICMP packets.
