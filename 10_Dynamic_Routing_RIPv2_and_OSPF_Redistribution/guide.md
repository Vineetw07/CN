# Experiment 10: Dynamic Routing via RIPv2 & OSPF–RIP Redistribution

## Objective
1. Build and verify **RIPv2** dynamic routing in Cisco Packet Tracer using a 3-router triangle (`R1`, `R2`, `R3`) and a 6-router ring (`Router0`–`Router5`).
2. Calculate RIP shortest paths in C++ using **hop count only** ([rip_hop_calc.cpp](rip_hop_calc.cpp)).
3. Show how **OSPF and RIPv2** work together on the same network through an **ASBR** (Autonomous System Boundary Router).

---

## 1. Key Concepts (Teacher Conditions 5 & 6)

### Teacher Condition 5: RIP Hop-Count-Only Metric (`1–15`, `16 = Unreachable`)
- **How RIP chooses paths:** RIP uses the **Bellman-Ford** distance-vector algorithm and measures path cost strictly by **hop count** (number of routers crossed). It completely ignores link bandwidth, speed, or delay.
- **Valid range (`1–15`):** A destination up to **15 hops** away is reachable.
- **Infinity (`16`):** Any route needing **16 or more hops** is treated as **unreachable (infinity)** to stop routing loops.

### Teacher Condition 6: Can OSPF and RIP Both Work on One Network?
- **Yes.** An **ASBR** (Autonomous System Boundary Router, such as `R2` below) runs **both** `router ospf 1` and `router rip` at the same time and performs **mutual route redistribution** with **seed metrics**:
  - **OSPF -> RIP (`redistribute ospf 1 metric 2`):** You must give a hop-count seed metric (`1–15`, here `2`). Without it, OSPF's higher cost metric would exceed `15` and RIP would mark the routes as unreachable (`16`).
  - **RIP -> OSPF (`redistribute rip metric 20 subnets`):** Injects RIP subnets into OSPF as External Type-2 (`O E2`) routes.

---

## 2. RIP Hop-Count Calculator (`rip_hop_calc.cpp`)

[rip_hop_calc.cpp](rip_hop_calc.cpp) builds the routing table from any chosen source router using only hop count (`0` = self, `1–15` = reachable, `16` = unreachable).

### Compile and Run
```powershell
g++ -std=c++11 -Wall -Wextra -Werror rip_hop_calc.cpp -o rip_hop_calc.exe
.\rip_hop_calc.exe
```

### Sample Input & Output (3-Router Triangle: `0-1`, `1-2`, `0-2`, Source `0`)
```text
Enter number of router nodes (1-20): 3
Enter number of adjacency connections (links): 3
Enter connection 1 (u v): 0 1
Enter connection 2 (u v): 1 2
Enter connection 3 (u v): 0 2

Enter Source Router (0 to 2): 0

------------------------------------------------------------
RIP ROUTING TABLE (Source Router: R0)
Metric: HOP COUNT ONLY (Max: 15 hops, 16 = Infinity/Unreachable)
------------------------------------------------------------
Destination     Next Hop        Metric (Hops)   Status
------------------------------------------------------------
R0              Direct          0               Connected
R1              R1              1               Reachable
R2              R2              1               Reachable
------------------------------------------------------------
```

---

## 3. Packet Tracer Connections & Required Components

### Required Components
| Topology | Components | Qty | Purpose |
| :--- | :--- | :---: | :--- |
| **3-Router RIP Triangle** | `2911` Routers (`R1`, `R2`, `R3`), `2960-24TT` Switches (`SW1`, `SW2`), `PC-PT` (`PC1`, `PC2`) | 3R, 2SW, 2PC | Redundant triangle with LANs `192.168.1.0/24` & `192.168.3.0/24` |
| **6-Router RIPv2 Ring** | `2911` Routers (`Router0`–`Router5`), `2960-24TT` Switches, `PC-PT` hosts | 6R, 6SW, 24PC | Multi-hop RIPv2 ring convergence & simulation |
| **OSPF–RIPv2 ASBR** | `R1` (OSPF Area 0), `R2` (ASBR running OSPF + RIPv2), `R3` (RIPv2) | 3R | Mutual route redistribution across OSPF and RIPv2 |

### Port-to-Port Connections (3-Router RIP Triangle)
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

## 4. Copy-Paste Cisco IOS Configurations

Full router configurations are saved in [rip_configuration.txt](rip_configuration.txt) and [ospf_rip_redistribution.txt](ospf_rip_redistribution.txt).

### A. `Router2` RIPv2 Configuration (6-Router Ring)
- `version 2` enables classless masks and multicast updates (`224.0.0.9`).
- `no auto-summary` keeps `/30` WAN subnets intact.
- `passive-interface GigabitEthernet0/0` stops unnecessary RIP updates toward host PCs while still advertising `192.168.30.0/24`.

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
Runs both OSPF Area 0 and RIPv2 on `R2` and exchanges routes in both directions with seed metrics.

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

---

## 5. Verification (`show ip route`, `show ip protocols`, `show ip rip database`, `ping`)
```text
C:\>ping 192.168.3.10
Reply from 192.168.3.10: bytes=32 time=11ms TTL=126
Packets: Sent = 4, Received = 4, Lost = 0 (0% loss)
```

![Router2 RIP Routing Table and Protocol Verification](rip_cli.png)

![Router2 RIP Database](rip_database_cli.png)

![Packet Tracer RIP and ICMP Simulation](rip_simulation.png)
