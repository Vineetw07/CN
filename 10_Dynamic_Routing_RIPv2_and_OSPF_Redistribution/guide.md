# Experiment 10: Dynamic Routing via RIPv2 & OSPF–RIP Redistribution

## Objective
1. Build and verify **RIPv2** dynamic routing in Cisco Packet Tracer ([ass10_RIP.pkt](ass10_RIP.pkt)) using a 3-router triangle (`R1`, `R2`, `R3`) and a 6-router ring (`Router0`–`Router5`).
2. Prove **OSPF and RIPv2** work together on the same network ([ass10_RIP+OSPF.pkt](ass10_RIP+OSPF.pkt)) through an **ASBR** (Autonomous System Boundary Router) performing mutual route redistribution (**Teacher Condition 6**).
3. Calculate RIP shortest paths in C++ using **hop count only** ([rip_hop_calc.cpp](rip_hop_calc.cpp)) (**Teacher Condition 5**).

---

## 1. Packet Tracer Files & Connections

### Included Packet Tracer Files
| File | Topology | Routing Setup |
| :--- | :--- | :--- |
| [ass10_RIP.pkt](ass10_RIP.pkt) | 3-Router Triangle (`R1`, `R2`, `R3`, `PC0`, `PC1`) | Pure **RIPv2** across all 3 routers |
| [ass10_RIP+OSPF.pkt](ass10_RIP+OSPF.pkt) | 3-Router Triangle (`R1`, `R2` ASBR, `R3`, `PC0`, `PC1`) | **OSPF** (`R1 ↔ R2`) + **RIPv2** (`R2 ↔ R3`) bridged by ASBR `R2` |

### Required Components
| Topology | Components | Qty | Purpose |
| :--- | :--- | :---: | :--- |
| **3-Router Triangle (`ass10_RIP.pkt` / `ass10_RIP+OSPF.pkt`)** | `2911` Routers (`R1`, `R2`, `R3`), `PC-PT` (`PC0`, `PC1`), optional `2960-24TT` Switches (`SW1`, `SW2`) | 3R, 2PC | Redundant triangle with LANs `192.168.1.0/24` & `192.168.3.0/24` |
| **6-Router RIPv2 Ring** | `2911` Routers (`Router0`–`Router5`), `2960-24TT` Switches, `PC-PT` hosts | 6R, 6SW, 24PC | Multi-hop RIPv2 ring convergence & simulation |

### Topology A: 3-Router Triangle Wiring & IP Table (`ass10_RIP.pkt` & `ass10_RIP+OSPF.pkt`)
*(Use **Copper Cross-Over** for direct `Router ↔ Router` and `PC ↔ Router` links, or **Copper Straight-Through** if switches `SW1`/`SW2` sit between PCs and routers as in the triangle diagram.)*

| From Device | Port | To Device | Port | Subnet / Mask | Configured IPs | Role in `ass10_RIP+OSPF.pkt` |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `PC0` | `Fa0` | `R1` *(via `SW1`)* | `Gig0/0` | `192.168.1.0 /24` | `PC0 = .10`, `R1 = .1` | **OSPF Area 0** LAN |
| `R1` | `Gig0/1` | `R2` | `Gig0/0` | `10.0.12.0 /30` | `R1 = .1`, `R2 = .2` | **OSPF Area 0** WAN |
| `R2` | `Gig0/1` | `R3` | `Gig0/1` | `10.0.23.0 /30` | `R2 = .1`, `R3 = .2` | **RIPv2** WAN |
| `R1` | `Gig0/2` | `R3` | `Gig0/2` | `10.0.13.0 /30` | `R1 = .1`, `R3 = .2` | Active in `ass10_RIP.pkt`; **shut down** in `ass10_RIP+OSPF.pkt` so traffic crosses ASBR `R2` |
| `R3` *(via `SW2`)* | `Gig0/0` | `PC1` | `Fa0` | `192.168.3.0 /24` | `R3 = .1`, `PC1 = .10` | **RIPv2** LAN |

**PC Static IP Setup (`Desktop -> IP Configuration`):**
- **`PC0`:** IP `192.168.1.10` | Mask `255.255.255.0` | Default Gateway `192.168.1.1`
- **`PC1`:** IP `192.168.3.10` | Mask `255.255.255.0` | Default Gateway `192.168.3.1`

![Cisco Packet Tracer 3-Router RIP Topology](rip_triangle_topology.png)

### Topology B: 6-Router RIPv2 Ring Wiring
- **Ring WAN Links (`Cross-Over`, `/30` subnets):** `Router0 ↔ Router1` (`10.0.12.0/30`), `Router1 ↔ Router2` (`10.0.23.0/30`), `Router2 ↔ Router3` (`10.0.34.0/30`), `Router3 ↔ Router4` (`10.0.45.0/30`), `Router4 ↔ Router5` (`10.0.56.0/30`), `Router5 ↔ Router0` (`10.0.16.0/30`).
- **LANs (`Straight-Through`):** Each `RouterK Gig0/0` (`192.168.(K+1)0.1/24`) connects to `SwitchK Fa0/24` with 4 PCs (`Fa0/1–Fa0/4`).

![Cisco Packet Tracer 6-Router RIPv2 Ring Topology](rip_topology.png)

---

## 2. Copy-Paste Cisco IOS CLI Configurations

Standalone reference scripts are also saved in [rip_configuration.txt](rip_configuration.txt) and [ospf_rip_redistribution.txt](ospf_rip_redistribution.txt).

### Part A: Pure RIPv2 Triangle ([ass10_RIP.pkt](ass10_RIP.pkt))

**`R1 -> CLI`:**
```cisco
enable
configure terminal
hostname R1
no ip domain-lookup
interface GigabitEthernet0/0
 ip address 192.168.1.1 255.255.255.0
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 10.0.12.1 255.255.255.252
 no shutdown
 exit
interface GigabitEthernet0/2
 ip address 10.0.13.1 255.255.255.252
 no shutdown
 exit
router rip
 version 2
 no auto-summary
 network 192.168.1.0
 network 10.0.0.0
 exit
end
write memory
```

**`R2 -> CLI`:**
```cisco
enable
configure terminal
hostname R2
no ip domain-lookup
interface GigabitEthernet0/0
 ip address 10.0.12.2 255.255.255.252
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 10.0.23.1 255.255.255.252
 no shutdown
 exit
router rip
 version 2
 no auto-summary
 network 10.0.0.0
 exit
end
write memory
```

**`R3 -> CLI`:**
```cisco
enable
configure terminal
hostname R3
no ip domain-lookup
interface GigabitEthernet0/0
 ip address 192.168.3.1 255.255.255.0
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 10.0.23.2 255.255.255.252
 no shutdown
 exit
interface GigabitEthernet0/2
 ip address 10.0.13.2 255.255.255.252
 no shutdown
 exit
router rip
 version 2
 no auto-summary
 network 192.168.3.0
 network 10.0.0.0
 exit
end
write memory
```

---

### Part B: OSPF + RIPv2 Mutual Redistribution ([ass10_RIP+OSPF.pkt](ass10_RIP+OSPF.pkt))

**`R1 -> CLI` (Pure OSPF Area 0 Side):**
```cisco
enable
configure terminal
hostname R1
no ip domain-lookup
no router rip
interface GigabitEthernet0/0
 ip address 192.168.1.1 255.255.255.0
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 10.0.12.1 255.255.255.252
 no shutdown
 exit
interface GigabitEthernet0/2
 shutdown
 exit
router ospf 1
 router-id 1.1.1.1
 network 192.168.1.0 0.0.0.255 area 0
 network 10.0.12.0 0.0.0.3 area 0
 exit
end
write memory
```

**`R2 -> CLI` (ASBR — Runs BOTH OSPF & RIPv2):**
```cisco
enable
configure terminal
hostname R2
no ip domain-lookup
no router rip
no router ospf 1
interface GigabitEthernet0/0
 ip address 10.0.12.2 255.255.255.252
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 10.0.23.1 255.255.255.252
 no shutdown
 exit
router ospf 1
 router-id 2.2.2.2
 network 10.0.12.0 0.0.0.3 area 0
 redistribute rip metric 20 subnets
 exit
router rip
 version 2
 no auto-summary
 network 10.0.23.0
 redistribute ospf 1 metric 2
 exit
end
write memory
```

**`R3 -> CLI` (Pure RIPv2 Side):**
```cisco
enable
configure terminal
hostname R3
no ip domain-lookup
no router ospf 1
interface GigabitEthernet0/0
 ip address 192.168.3.1 255.255.255.0
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 10.0.23.2 255.255.255.252
 no shutdown
 exit
interface GigabitEthernet0/2
 shutdown
 exit
router rip
 version 2
 no auto-summary
 network 192.168.3.0
 network 10.0.23.0
 exit
end
write memory
```

---

### Part C: `Router2` Configuration (6-Router Ring Screenshot)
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

---

## 3. Verification in CLI & Simulation Mode

1. **For `ass10_RIP.pkt` (Run at `R1#` or `Router2#`):**
   ```cisco
   show ip route rip        ! Look for 'R 192.168.3.0/24 [120/1] via 10.0.13.2'
   show ip protocols        ! Confirms RIPv2, 30s/180s/240s timers, advertised networks
   show ip rip database     ! Shows all learned RIP paths and hop counts
   ```
2. **For `ass10_RIP+OSPF.pkt` (Proving Coexistence):**
   - On `R1#`: `show ip route` &rarr; shows **`O E2 192.168.3.0/24 [110/20] via 10.0.12.2`** (RIP route translated into OSPF).
   - On `R2#`: `show ip protocols` &rarr; shows **both** `"ospf 1"` and `"rip"` running simultaneously.
   - On `R3#`: `show ip route` &rarr; shows **`R 192.168.1.0/24 [120/2] via 10.0.23.1`** (OSPF route translated into RIP with seed metric `2`).
3. **Host Ping (`PC0 -> Desktop -> Command Prompt`):**
   ```text
   ping 192.168.3.10
   ```
4. **Simulation Mode:** Switch bottom-right tab from **Realtime** to **Simulation** &rarr; **Edit Filters &rarr; IPv4** &rarr; enable **`RIP`**, **`OSPF`**, and **`ICMP`** to watch both routing updates and `PC0 → PC1` pings travel across OSPF and RIP.

![Router2 RIP Routing Table and Protocol Verification](rip_cli.png)

![Router2 RIP Database](rip_database_cli.png)

![Packet Tracer RIP and ICMP Simulation](rip_simulation.png)

---

## 4. C++ RIP Hop-Count Calculator ([rip_hop_calc.cpp](rip_hop_calc.cpp))

Models up to `20` routers using unweighted adjacency (`adj[u][v] = 1`) and `INF = 16`, printing each destination's `Next Hop` and hop metric (`0..15` reachable, `16 = Unreachable`).

```powershell
g++ -std=c++11 -Wall -Wextra -Werror rip_hop_calc.cpp -o rip_hop_calc.exe
.\rip_hop_calc.exe
```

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

## 5. Explanation of Each Part (Exam & Viva Reference)

### A. What Each RIPv2 CLI Command Does
- `router rip` &rarr; Starts the RIP distance-vector routing process (Bellman-Ford algorithm).
- `version 2` &rarr; Enables **RIPv2**, which sends subnet masks (supporting `/30` VLSM links) and uses multicast `224.0.0.9` instead of RIPv1 broadcasts (`255.255.255.255`).
- `no auto-summary` &rarr; Prevents RIP from collapsing `10.0.12.0/30` and `10.0.13.0/30` into a classful `10.0.0.0/8` summary.
- `network 10.0.0.0` &rarr; Turns RIP on for every interface whose IP begins with `10.x.x.x` and advertises those subnets.
- `passive-interface GigabitEthernet0/0` &rarr; Stops periodic 30-second RIP updates toward host PCs while still advertising that LAN to neighbor routers.
- `no ip domain-lookup` &rarr; Stops the router CLI from freezing on DNS lookups when a command typo occurs.
- `write memory` &rarr; Saves the running configuration from RAM to NVRAM.

### B. How to Read `show ip route rip` & `show ip protocols`
- **`R 192.168.3.0/24 [120/1] via 10.0.13.2, GigabitEthernet0/2`:**
  - `R` = Learned via RIP.
  - `120` = **Administrative Distance (AD)** of RIP (vs `110` for OSPF, `1` for Static, `0` for Connected).
  - `1` = **Metric (Hop Count)** — `1` router hop directly via `R3`, beating the `2`-hop route via `R2`.
- **Equal-Cost Load Balancing (`10.0.23.0/30`):** When two paths have the exact same hop count (`[120/1]`), RIP installs both routes simultaneously.
- **RIP Timers (`show ip protocols`):** Sends updates every **`30` seconds**, marks a silent route invalid after **`180` seconds**, and flushes it after **`240` seconds**.

### C. Teacher Condition 5: Why RIP Uses Hop Count Only (`1–15`, `16 = Infinity`)
- RIP judges routes strictly by **number of router hops** and ignores link bandwidth or delay.
- Only paths of **`1` to `15` hops** are reachable; **`16`** represents **infinity (unreachable)** to prevent count-to-infinity routing loops.
- [rip_hop_calc.cpp](rip_hop_calc.cpp) implements this using **Bellman-Ford** (`n - 1` relaxation rounds) and stores `next_hop[v]` (the immediate neighbor interface out of `src`).

### D. Teacher Condition 6: How OSPF & RIP Work Together (`ass10_RIP+OSPF.pkt`)
- **Why an ASBR is needed:** OSPF (`AD 110`, cost metric) and RIP (`AD 120`, hop count `1–15`) speak different languages. An **ASBR (`R2`)** runs both protocols and performs **mutual route redistribution**:
  - **OSPF &rarr; RIP (`redistribute ospf 1 metric 2`):** A hop-count seed metric (`1–15`, here `2`) is **mandatory**; without it, OSPF's higher cost exceeds `15` and RIP treats those routes as unreachable (`16`).
  - **RIP &rarr; OSPF (`redistribute rip metric 20 subnets`):** Injects RIP subnets into OSPF as External Type-2 (`O E2`) routes while keeping subnet masks intact (`subnets`).
- **Why `Gig0/2` (`R1 ↔ R3`) is shut down in `ass10_RIP+OSPF.pkt`:** Forces traffic to cross `R1 (OSPF) → R2 (ASBR) → R3 (RIPv2)`, proving end-to-end interoperability across both routing domains.
