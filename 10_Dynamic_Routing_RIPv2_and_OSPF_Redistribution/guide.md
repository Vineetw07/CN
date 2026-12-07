# Experiment 10: Dynamic Routing via RIPv2 & OSPF–RIP Redistribution (Cisco Packet Tracer + C++)

## Objective
1. Build and verify **RIPv2** dynamic routing in Cisco Packet Tracer using a **3-router triangle** (`R1`, `R2`, `R3`) and a **6-router ring** (`Router0`–`Router5`).
2. Calculate RIP shortest paths in C++ using **hop count only** ([rip_hop_calc.cpp](rip_hop_calc.cpp)).
3. Configure an **ASBR** (Autonomous System Boundary Router) to run **OSPF and RIPv2 together** with mutual redistribution.

---

## 1. Key Concepts Needed for Viva
- **How RIP Selects Routes:** Uses the **Bellman-Ford** distance-vector algorithm and measures distance strictly by **hop count** (number of routers crossed). Bandwidth and link speed are ignored.
- **Valid Hop Range (`1–15`) & Infinity (`16`):** Routes 1 to 15 hops away are reachable; `16` = **Unreachable (Infinity)** to stop count-to-infinity routing loops.
- **RIPv2 vs RIPv1:** Adding `version 2` and `no auto-summary` sends subnet masks (supports `/30` WAN links) via multicast `224.0.0.9`.
- **Coexisting OSPF + RIP (ASBR):** One border router (`R2`) runs both `router ospf 1` and `router rip` and shares routes both ways with seed metrics (`redistribute ospf 1 metric 2` and `redistribute rip metric 20 subnets`).

---

## 2. Topology A: 3-Router RIPv2 Triangle Setup

![Cisco Packet Tracer 3-Router RIP Topology](rip_triangle_topology.png)

### Components & Exact Port-to-Port Wiring
| From Device | Source Port | Cable Type | To Device | Destination Port | Subnet / IP Plan |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `PC1` | `FastEthernet0` | **Copper Straight-Through** | `SW1` (`2960-24TT`) | `FastEthernet0/1` | `192.168.1.10 /24`, GW `192.168.1.1` |
| `SW1` | `FastEthernet0/24` | **Copper Straight-Through** | `R1` (`2911`) | `GigabitEthernet0/0` | `R1 Gig0/0`: `192.168.1.1 /24` |
| `R1` | `GigabitEthernet0/1` | **Copper Cross-Over** | `R2` (`2911`) | `GigabitEthernet0/0` | `10.0.12.0 /30` (`R1=.1`, `R2=.2`) |
| `R2` | `GigabitEthernet0/1` | **Copper Cross-Over** | `R3` (`2911`) | `GigabitEthernet0/1` | `10.0.23.0 /30` (`R2=.1`, `R3=.2`) |
| `R1` | `GigabitEthernet0/2` | **Copper Cross-Over** | `R3` (`2911`) | `GigabitEthernet0/2` | `10.0.13.0 /30` (`R1=.1`, `R3=.2`) |
| `R3` | `GigabitEthernet0/0` | **Copper Straight-Through** | `SW2` (`2960-24TT`) | `FastEthernet0/24` | `R3 Gig0/0`: `192.168.3.1 /24` |
| `SW2` | `FastEthernet0/1` | **Copper Straight-Through** | `PC2` | `FastEthernet0` | `192.168.3.10 /24`, GW `192.168.3.1` |

### Step-by-Step Build (Triangle)
1. **Configure PCs (`Desktop -> IP Configuration -> Static`):**
   - `PC1`: IP `192.168.1.10`, Mask `255.255.255.0`, Gateway `192.168.1.1`
   - `PC2`: IP `192.168.3.10`, Mask `255.255.255.0`, Gateway `192.168.3.1`
2. **Enable RIPv2 on `R1`, `R2`, `R3` (`CLI` tab, answer `no` to initial dialog):**
   - **`R1 -> CLI`:**
     ```cisco
     enable
     configure terminal
     hostname R1
     interface Gig0/0
      ip address 192.168.1.1 255.255.255.0
      no shutdown
      exit
     interface Gig0/1
      ip address 10.0.12.1 255.255.255.252
      no shutdown
      exit
     interface Gig0/2
      ip address 10.0.13.1 255.255.255.252
      no shutdown
      exit
     router rip
      version 2
      no auto-summary
      passive-interface Gig0/0
      network 192.168.1.0
      network 10.0.0.0
      exit
     end
     write memory
     ```
   - **`R2 -> CLI`:**
     ```cisco
     enable
     configure terminal
     hostname R2
     interface Gig0/0
      ip address 10.0.12.2 255.255.255.252
      no shutdown
      exit
     interface Gig0/1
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
   - **`R3 -> CLI`:**
     ```cisco
     enable
     configure terminal
     hostname R3
     interface Gig0/0
      ip address 192.168.3.1 255.255.255.0
      no shutdown
      exit
     interface Gig0/1
      ip address 10.0.23.2 255.255.255.252
      no shutdown
      exit
     interface Gig0/2
      ip address 10.0.13.2 255.255.255.252
      no shutdown
      exit
     router rip
      version 2
      no auto-summary
      passive-interface Gig0/0
      network 192.168.3.0
      network 10.0.0.0
      exit
     end
     write memory
     ```

---

## 3. Topology B: 6-Router RIPv2 Ring (Matches CLI & Simulation Screenshots)

![Cisco Packet Tracer 6-Router RIPv2 Ring Topology](rip_topology.png)

### How the 6-Router Ring (`Router0`–`Router5`) Is Wired
- **Ring WAN Links (`Cross-Over`, `/30` subnets):** Connect `Router0 Gig0/1 &harr; Router1 Gig0/1` (`10.0.12.0/30` or sequential link), `Router1 &harr; Router2` (`10.0.23.0/30`), `Router2 &harr; Router3` (`10.0.34.0/30`), `Router3 &harr; Router4` (`10.0.45.0/30`), `Router4 &harr; Router5` (`10.0.56.0/30`), and `Router5 &harr; Router0` (`10.0.16.0/30`).
- **LANs (`Straight-Through`):** Each `RouterK Gig0/0` (`192.168.(K+1)0.1/24`) connects to `SwitchK Fa0/24`, with 4 PCs (`Fa0/1–Fa0/4`).
- **`Router2 -> CLI` Configuration (Matches Screenshots Below):**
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
- **Why `passive-interface GigabitEthernet0/0`?** Stops sending periodic 30-second RIP multicast broadcasts toward end-user PCs while still advertising `192.168.30.0/24` out to neighboring routers.

---

## 4. Topology C: OSPF–RIPv2 Mutual Redistribution (ASBR `R2`)

Full 3-router copy-paste configs (`R1` Pure OSPF &harr; `R2` ASBR &harr; `R3` Pure RIPv2) are in [ospf_rip_redistribution.txt](ospf_rip_redistribution.txt) (and standalone RIP configs in [rip_configuration.txt](rip_configuration.txt)).

- **Wiring:** `PC1 &rarr; R1 Fa0/0` (`192.168.10.0/24`), `R1 Se0/0/0 &harr; R2 Se0/0/0` (`10.1.1.0/30` in OSPF Area `0`), `R2 Se0/0/1 &harr; R3 Se0/0/1` (`10.2.2.0/30` in RIPv2), `R3 Fa0/0 &rarr; PC2` (`192.168.20.0/24`).
- **Key `R2` ASBR CLI Block:**
  ```cisco
  router ospf 1
   router-id 2.2.2.2
   network 10.1.1.0 0.0.0.3 area 0
   redistribute rip metric 20 subnets    ! injects RIP routes as 'O E2' with subnet masks
   exit
  router rip
   version 2
   no auto-summary
   network 10.0.0.0
   redistribute ospf 1 metric 2          ! MUST pass seed metric <= 15 (here 2 hops)
   exit
  ```

---

## 5. Verification in CLI & Simulation Mode

1. **CLI Verification (Run at `Router2#`):**
   ```cisco
   show ip route           ! Look for 'R <net> [120/hops] via <next-hop>'
   show ip protocols       ! Shows RIP version 2, 30s/180s timers, passive interfaces
   show ip rip database    ! Shows equal-cost 3-hop paths across both sides of the ring
   ```
2. **Host Ping Test (`PC0 -> Desktop -> Command Prompt`):**
   ```text
   ping 192.168.3.10       ! For Triangle (or cross-ring PC IP e.g. 192.168.60.10)
   ```
3. **Simulation Mode Test:** Switch bottom-right tab from **Realtime** to **Simulation** &rarr; click **Edit Filters &rarr; IPv4** &rarr; check only **`ICMP`** and **`RIP`** &rarr; add a **Simple PDU (`P`)** or inspect scheduled RIP packets forwarding hop-by-hop across routers.

![Router2 RIP Routing Table and Protocol Verification](rip_cli.png)

![Router2 RIP Database](rip_database_cli.png)

![Packet Tracer RIP and ICMP Simulation](rip_simulation.png)

---

## 6. C++ RIP Hop-Count Calculator ([rip_hop_calc.cpp](rip_hop_calc.cpp))

Models `n` routers (max `20`), unweighted adjacency `adj[u][v] = 1`, `INF = 16`, and prints every destination's `Next Hop` and hop count (`0..15` or `16 = Unreachable`).

```powershell
g++ -std=c++11 -Wall -Wextra -Werror rip_hop_calc.cpp -o rip_hop_calc.exe
.\rip_hop_calc.exe
```
