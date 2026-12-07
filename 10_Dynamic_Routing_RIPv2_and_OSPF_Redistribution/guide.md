# Experiment 10: Dynamic Routing Deployment via RIPv2 & OSPF–RIP Redistribution

## Objective
Configure Routing Information Protocol version 2 (RIPv2) in Cisco Packet Tracer using a 3-router triangle (`R1`, `R2`, `R3`, switches `SW1`/`SW2`, hosts `PC1`/`PC2`) and 6-router ring topology, verify hop-count routing (`ping` & `show ip route`), and demonstrate OSPF–RIPv2 mutual route redistribution on an ASBR. *(Follows Assignment 9 of the course PDF using Cisco Packet Tracer topology & CLI verification.)*

---

## 1. Connections, Required Components & Setup

### Required Components (Cisco Packet Tracer)
| Topology | Components | Qty | Purpose |
| :--- | :--- | :---: | :--- |
| **3-Router RIP Triangle (Course PDF)** | `2911` Routers (`R1`, `R2`, `R3`), `2960-24TT` Switches (`SW1`, `SW2`), `PC-PT` (`PC1`, `PC2`) | 3R, 2SW, 2PC | Redundant triangle path with LANs `192.168.1.0/24` & `192.168.3.0/24` |
| **6-Router RIPv2 Ring** | `2911` Routers (`Router0`–`Router5`), `2960-24TT` Switches, `PC-PT` hosts | 6R, 6SW, 24PC | Multi-hop RIPv2 ring convergence & simulation |
| **OSPF–RIPv2 ASBR** | `R1` (OSPF Area 0), `R2` (ASBR bridging OSPF+RIP), `R3` (RIPv2) | 3R | Mutual route redistribution across routing domains |

### Port-to-Port Connections (3-Router RIP Triangle Topology)
| Source | Port | Cable | Destination | Port |
| :--- | :--- | :--- | :--- | :--- |
| `PC1` | `Fa0` | Copper Straight-Through | `SW1` | `Fa0/1` |
| `SW1` | `Fa0/24` | Copper Straight-Through | `R1` | `Gig0/0` |
| `R1` | `Gig0/1` | Copper Cross-Over | `R2` | `Gig0/0` |
| `R2` | `Gig0/1` | Copper Cross-Over | `R3` | `Gig0/1` |
| `R1` | `Gig0/2` | Copper Cross-Over | `R3` | `Gig0/2` |
| `R3` | `Gig0/0` | Copper Straight-Through | `SW2` | `Fa0/24` |
| `SW2` | `Fa0/1` | Copper Straight-Through | `PC2` | `Fa0` |

![Cisco Packet Tracer 3-Router RIP Topology](rip_triangle_topology.png)

![Cisco Packet Tracer 6-Router RIPv2 Ring Topology](rip_topology.png)

---

## 2. Copy-Paste Cisco IOS Configurations

Full aligned configurations are saved in [rip_configuration.txt](rip_configuration.txt) and [ospf_rip_redistribution.txt](ospf_rip_redistribution.txt).

### A. `Router2` RIPv2 Configuration (6-Router Ring)
**Use & Logic:** `version 2` enables classless VLSM and multicast updates (`224.0.0.9`), `no auto-summary` preserves `/30` WAN masks, and `passive-interface GigabitEthernet0/0` suppresses RIP broadcasts toward end-host LANs while still advertising `192.168.30.0/24`.
```cisco
enable
configure terminal
hostname Router2
interface GigabitEthernet0/0
 ip address 192.168.30.1 255.255.255.0
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 10.0.23.2 255.255.255.252
 no shutdown
 exit
interface GigabitEthernet0/2
 ip address 10.0.34.1 255.255.255.252
 no shutdown
 exit
router rip
 version 2
 no auto-summary
 passive-interface GigabitEthernet0/0
 network 10.0.0.0
 network 192.168.30.0
 exit
end
write memory
```

### B. ASBR (`R2`) Mutual OSPF–RIPv2 Redistribution
**Use & Logic:** An ASBR runs both `router ospf 1` and `router rip`. Injecting OSPF into RIP **requires** an explicit hop-count seed metric (`metric 2`), because OSPF costs exceed RIP's `15`-hop limit.
```cisco
router ospf 1
 router-id 2.2.2.2
 network 10.1.1.0 0.0.0.3 area 0
 redistribute rip metric 20 subnets
 exit
router rip
 version 2
 no auto-summary
 network 10.0.0.0
 redistribute ospf 1 metric 2
 exit
```

### Verification (`show ip route`, `show ip protocols`, `ping 192.168.3.10`)
```text
C:\>ping 192.168.3.10
Reply from 192.168.3.10: bytes=32 time=11ms TTL=126
Packets: Sent = 4, Received = 4, Lost = 0 (0% loss)
```
![Router2 RIP Routing Table and Protocol Verification](rip_cli.png)

![Router2 RIP Database](rip_database_cli.png)

![Packet Tracer RIP and ICMP Simulation](rip_simulation.png)
