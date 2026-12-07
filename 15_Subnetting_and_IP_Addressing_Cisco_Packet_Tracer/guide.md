# Experiment 15: Subnetting and IP Addressing Schemes using Cisco Packet Tracer

## Objective
Design a CIDR `/26` subnetting scheme dividing `192.168.1.0/24` into 4 equal subnetworks, build the multi-subnet topology in Cisco Packet Tracer (following Assignment 15 of the course PDF), and verify inter-subnet `ping` connectivity.

---

## 1. Connections, Required Components & Setup

### Required Components (Cisco Packet Tracer)
| Topology | Devices | Qty | Purpose |
| :--- | :--- | :---: | :--- |
| **Single-Router Two-Subnet (Course PDF)** | `1941` (`Router0`), `2960-24TT` (`Switch0`, `Switch1`), `PC-PT` (`PC0`–`PC3`) | 1R, 2SW, 4PC | Connects two `/26` subnets across `Router0` `Gig0/0` & `Gig0/1` |
| **Dual-Router Subnetting** | `2911` (`Router7`, `Router9`), `2960-24TT` (`Switch3`, `Switch0`), `PC-PT` (`PC0`, `PC4`, `PC5`, `PC6`) | 2R, 2SW, 4PC | Multi-router `/26` routing ([ass4_subnetting.pkt](ass4_subnetting.pkt)) |

### CIDR `/26` Subnet Allocation (`192.168.1.0/24`, Mask `255.255.255.192`)
| Subnet | Network Address | Usable Host Range | Broadcast | Default Gateway |
| :---: | :--- | :--- | :--- | :--- |
| 1 | `192.168.1.0/26` | `192.168.1.1 – 192.168.1.62` | `192.168.1.63` | `192.168.1.1` |
| 2 | `192.168.1.64/26` | `192.168.1.65 – 192.168.1.126` | `192.168.1.127` | `192.168.1.65` |
| 3 | `192.168.1.128/26` | `192.168.1.129 – 192.168.1.190` | `192.168.1.191` | `192.168.1.129` |
| 4 | `192.168.1.192/26` | `192.168.1.193 – 192.168.1.254` | `192.168.1.255` | `192.168.1.193` |

### Port-to-Port Connections (PDF Topology: `Router0` + `Switch0` + `Switch1`)
| Source | Port | Cable | Destination | Port |
| :--- | :--- | :--- | :--- | :--- |
| `PC0`, `PC1` | `Fa0` | Copper Straight-Through | `Switch0` | `Fa0/1`, `Fa0/2` |
| `Switch0` | `Fa0/24` | Copper Straight-Through | `Router0` | `Gig0/0` |
| `Router0` | `Gig0/1` | Copper Straight-Through | `Switch1` | `Fa0/24` |
| `PC2`, `PC3` | `Fa0` | Copper Straight-Through | `Switch1` | `Fa0/1`, `Fa0/2` |

![Cisco Packet Tracer Subnetting Topology (Course PDF)](subnetting_pt_topology.png)

![Cisco Packet Tracer Dual-Router Subnetting Topology](subnetting_topology.png)

---

## 2. Copy-Paste Cisco IOS Configurations

Full aligned configurations are saved in [subnetting_design.txt](subnetting_design.txt).

### A. Single-Router Two-Subnet Setup (`Router0` — Course PDF)
**Use & Logic:** Assigns `192.168.1.1/25` (or `/26`) to `Gig0/0` (Subnet A: `PC0` `192.168.1.10`) and `192.168.1.129/25` (or `.65/26`) to `Gig0/1` (Subnet B: `PC2` `192.168.1.140`) so `Router0` routes directly connected subnets.
```cisco
enable
configure terminal
hostname Router0
interface GigabitEthernet0/0
 ip address 192.168.1.1 255.255.255.128
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 192.168.1.129 255.255.255.128
 no shutdown
 exit
end
write memory
```

### B. Dual-Router `/26` Static Routing (`Router7` & `Router9`)
**Use & Logic:** Uses static `ip route` entries across a `/30` inter-router link (`192.168.1.128/30`) to connect two `/26` LANs. See [subnetting_design.txt](subnetting_design.txt) for both `Router7`/`Router9` and Router-on-a-Stick (`dot1Q`) copy-paste blocks.

### Verification (`PC0` Command Prompt)
```text
C:\> ping 192.168.1.140
C:\> ping 192.168.1.10
```
