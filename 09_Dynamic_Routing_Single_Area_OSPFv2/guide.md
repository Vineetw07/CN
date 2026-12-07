# Experiment 9: Dynamic Routing Deployment via Single-Area OSPFv2

## Objective
Configure single-area OSPFv2 (Area 0) across a 3-router triangle topology in Cisco Packet Tracer (with optional in-line Sniffer) and run the C++ Dijkstra link-cost calculator.

## C++ Code
- [ospf_cost_calc.cpp](ospf_cost_calc.cpp) — Shortest-path routing calculator using cumulative OSPF link cost ($10^8 / \text{Bandwidth}$).

```powershell
g++ -std=c++11 ospf_cost_calc.cpp -o ospf_cost_calc.exe
.\ospf_cost_calc.exe
```

---

## Connections, Required Components & Setup

### Required Components (Cisco Packet Tracer)
- `3x Cisco 2911 / 2811` Routers (`R1`, `R2`, `R3`) + `2x PC-PT` (`PC1`, `PC2`) + optional `Sniffer0`
- Packet Tracer File: [ass9_ospf.pkt](ass9_ospf.pkt)

### Port-to-Port Connections & IP Table
| Source | Port | Cable | Destination | Port | Subnet / Wildcard |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `PC1` | `Fa0` | Cross-Over | `R1` | `Fa0/0` (`Gig0/0`) | `192.168.1.0/24` (`0.0.0.255`) |
| `R1` | `Se0/0/0` (`Gig0/1`) | Serial / Cross-Over | `R2` | `Se0/0/0` (`Gig0/0`) | `10.0.12.0/30` (`0.0.0.3`) |
| `R2` | `Se0/0/1` (`Gig0/1`) | Serial / Cross-Over | `R3` | `Se0/0/1` (`Gig0/1`) | `10.0.23.0/30` (`0.0.0.3`) |
| `R1` | `Se0/0/1` (`Gig0/2`) | Serial / Cross-Over | `R3` | `Se0/0/0` (`Gig0/2`) | `10.0.13.0/30` (`0.0.0.3`) |
| `R3` | `Fa0/0` (`Gig0/0`) | Cross-Over | `PC2` | `Fa0` | `192.168.3.0/24` (`0.0.0.255`) |

> **Sniffer Setup:** Insert `Sniffer0` between `R1 Gig0/2` $\leftrightarrow$ `Eth0` and `Eth1` $\leftrightarrow$ `R3 Gig0/2` using Copper Straight-Through cables.

![OSPFv2 3-Router Triangle Topology](ospf_triangle_topology.png)

![OSPFv2 Topology with In-Line Packet Sniffer](ospf_sniffer_topology.png)

---

## Copy-Paste Cisco IOS Configurations

Full copy-pasteable configs for `R1`, `R2`, and `R3` are in [ospf_cisco_config.txt](ospf_cisco_config.txt).

### `R1` Configuration (Router ID `1.1.1.1`)
**Use & Logic:** Configures LAN `192.168.1.1/24` and WAN `/30` links, starts `router ospf 1` with `router-id 1.1.1.1`, and advertises all connected subnets into `area 0` using wildcard masks.
```cisco
enable
configure terminal
hostname R1
interface FastEthernet0/0
 ip address 192.168.1.1 255.255.255.0
 no shutdown
 exit
interface Serial0/0/0
 ip address 10.0.12.1 255.255.255.252
 clock rate 64000
 no shutdown
 exit
interface Serial0/0/1
 ip address 10.0.13.1 255.255.255.252
 clock rate 64000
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
*(Verify with `show ip ospf neighbor`, `show ip route ospf`, and `ping 192.168.2.1`.)*
