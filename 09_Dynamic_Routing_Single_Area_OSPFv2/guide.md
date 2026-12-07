# Experiment 9: Dynamic Routing via Single-Area OSPFv2 (Cisco Packet Tracer + C++)

## Objective
Build a 3-router triangle network in Cisco Packet Tracer running **Single-Area OSPFv2 (Area 0)**, optionally insert an inline **Packet Sniffer (`Sniffer0`)** to inspect OSPF Hellos/LSAs, verify shortest-path routing with `ping`, and verify OSPF cost math in C++ ([ospf_cost_calc.cpp](ospf_cost_calc.cpp)).

![OSPFv2 3-Router Triangle Topology](ospf_triangle_topology.png)

---

## 1. Devices to Drag onto Canvas (Bottom-Left Palette)
| Category in Packet Tracer | Model | Label | Qty | Purpose |
| :--- | :--- | :--- | :---: | :--- |
| **Network Devices &rarr; Routers** | `2911` *(has 3 built-in `Gig0/0–0/2` ports)* | `R1`, `R2`, `R3` | 3 | Triangle routers sharing Area `0` topology |
| **End Devices** | `PC-PT` | `PC1`, `PC2` | 2 | Source & destination hosts on opposite LANs |
| **End Devices** *(Optional Sniffer Lab)* | `Sniffer` | `Sniffer0` | 1 | Captures live OSPF Hellos, LSAs & ICMP frames |
| **Connections** | **Copper Cross-Over** (dashed black line) | — | 5 | Connects *like* Ethernet/Router devices (`Router &harr; Router`, `PC &harr; Router` directly with no switch) |

> **Note:** [ospf_cisco_config.txt](ospf_cisco_config.txt) and [ass9_ospf.pkt](ass9_ospf.pkt) also provide the classic `2811` Serial (`Se0/0/0`, `Se0/0/1`, `Fa0/0`) variant with `clock rate 64000`. The CLI below matches the **Cisco 2911 GigabitEthernet** topology shown in both screenshots directly.

---

## 2. Exact Port-to-Port Wiring & IP Addressing Table
| From Device | Source Port | Cable Type | To Device | Destination Port | Link Network / Mask | Wildcard Mask (`area 0`) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `PC1` | `FastEthernet0` | **Copper Cross-Over** | `R1` | `GigabitEthernet0/0` | `192.168.1.0 /24` (`PC1=.10`, `R1=.1`) | `0.0.0.255` |
| `R1` | `GigabitEthernet0/1` | **Copper Cross-Over** | `R2` | `GigabitEthernet0/0` | `10.0.12.0 /30` (`R1=.1`, `R2=.2`) | `0.0.0.3` |
| `R2` | `GigabitEthernet0/1` | **Copper Cross-Over** | `R3` | `GigabitEthernet0/1` | `10.0.23.0 /30` (`R2=.1`, `R3=.2`) | `0.0.0.3` |
| `R1` | `GigabitEthernet0/2` | **Copper Cross-Over** | `R3` | `GigabitEthernet0/2` | `10.0.13.0 /30` (`R1=.1`, `R3=.2`) | `0.0.0.3` |
| `R3` | `GigabitEthernet0/0` | **Copper Cross-Over** | `PC2` | `FastEthernet0` | `192.168.3.0 /24` (`R3=.1`, `PC2=.10`) | `0.0.0.255` |

### Adding Inline `Sniffer0` (Optional — Matches Second Screenshot)
Delete the direct `R1 Gig0/2 &harr; R3 Gig0/2` cable and rewire through `Sniffer0` (`End Devices -> Sniffer`) using **Copper Straight-Through** cables:
- `R1 GigabitEthernet0/2` &mdash;[Copper Straight-Through]&rarr; `Sniffer0 Port0` (`Eth0`)
- `Sniffer0 Port1` (`Eth1`) &mdash;[Copper Straight-Through]&rarr; `R3 GigabitEthernet0/2`
- Click **`Sniffer0` &rarr; GUI** tab &rarr; click **Edit Filters** &rarr; enable **`OSPF`** and **`ICMP`** (under IPv4) to see live `Hello` packets (`224.0.0.5`) and pings!

![OSPFv2 Topology with In-Line Packet Sniffer](ospf_sniffer_topology.png)

---

## 3. Step 1 — Configure PC1 and PC2 Static IPs (GUI)
1. Click **`PC1`** &rarr; **Desktop** &rarr; **IP Configuration** &rarr; **Static**:
   - **IPv4 Address:** `192.168.1.10`
   - **Subnet Mask:** `255.255.255.0`
   - **Default Gateway:** `192.168.1.1` *(points to `R1 Gig0/0`)*
2. Click **`PC2`** &rarr; **Desktop** &rarr; **IP Configuration** &rarr; **Static**:
   - **IPv4 Address:** `192.168.3.10`
   - **Subnet Mask:** `255.255.255.0`
   - **Default Gateway:** `192.168.3.1` *(points to `R3 Gig0/0`)*

---

## 4. Step 2 — Configure `R1`, `R2`, and `R3` via CLI

For each router: click the router &rarr; **CLI** tab &rarr; answer **`no`** to the initial configuration dialog &rarr; paste its block cleanly.

### What Each OSPF Command Means
- `router ospf 1` &rarr; starts OSPFv2 process ID `1`.
- `router-id X.X.X.X` &rarr; sets a unique 32-bit OSPF identity (`1.1.1.1`, `2.2.2.2`, `3.3.3.3`).
- `network <net> <wildcard> area 0` &rarr; turns OSPF on for every interface inside `<net>` and puts all 3 routers into backbone **`area 0`**. Wildcard mask is `255.255.255.255 - SubnetMask` (`/24` &rarr; `0.0.0.255`, `/30` &rarr; `0.0.0.3`).

### `R1 -> CLI` (Router ID `1.1.1.1`)
```cisco
enable
configure terminal
hostname R1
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
router ospf 1
 router-id 1.1.1.1
 network 192.168.1.0 0.0.0.255 area 0
 network 10.0.12.0 0.0.0.3 area 0
 network 10.0.13.0 0.0.0.3 area 0
 exit
end
write memory
```

### `R2 -> CLI` (Router ID `2.2.2.2`)
```cisco
enable
configure terminal
hostname R2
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
 network 10.0.23.0 0.0.0.3 area 0
 exit
end
write memory
```

### `R3 -> CLI` (Router ID `3.3.3.3`)
```cisco
enable
configure terminal
hostname R3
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
router ospf 1
 router-id 3.3.3.3
 network 192.168.3.0 0.0.0.255 area 0
 network 10.0.23.0 0.0.0.3 area 0
 network 10.0.13.0 0.0.0.3 area 0
 exit
end
write memory
```

> **If using Serial `2811` routers instead:** Open [ospf_cisco_config.txt](ospf_cisco_config.txt) for `FastEthernet0/0` + `Serial0/0/0` / `Serial0/0/1` commands with `clock rate 64000`.

---

## 5. Step 3 — Verify OSPF Adjacency, Routes & End-to-End Ping

1. Click **Fast Forward Time (`Alt+D`)** twice so OSPF DR/BDR election completes (~40s simulated time).
2. **On `R1#` CLI:**
   ```cisco
   show ip ospf neighbor     ! Both 2.2.2.2 and 3.3.3.3 must show State: FULL
   show ip route ospf        ! Look for 'O 192.168.3.0/24 [110/2] via 10.0.13.2, Gig0/2'
   show ip ospf database     ! Lists shared Link-State Advertisements (LSAs)
   ```
3. **On `PC1` &rarr; Desktop &rarr; Command Prompt:**
   ```text
   ping 192.168.3.10
   ```
   *(First ping packet may timeout due to ARP; remaining 3 replies succeed!)*
4. **Test Dynamic Failover (Viva Proof):** Delete the `R1 &harr; R3` link or run `shutdown` on `R1 Gig0/2` &rarr; run `show ip route ospf` again &rarr; OSPF automatically reroutes traffic via upper backup path `R1 &rarr; R2 &rarr; R3`!

---

## 6. C++ Dijkstra Link-Cost Calculator
- [ospf_cost_calc.cpp](ospf_cost_calc.cpp) — Shortest-path routing calculator using cumulative OSPF link cost ($10^8 / \text{Bandwidth}$).

```powershell
g++ -std=c++11 ospf_cost_calc.cpp -o ospf_cost_calc.exe
.\ospf_cost_calc.exe
```
