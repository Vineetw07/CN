# Experiment 9: Dynamic Routing Deployment via Single-Area OSPFv2

## Objective
Configure single-area OSPFv2 (Area 0) across a 3-router triangle topology in Cisco Packet Tracer, inspect OSPF traffic with an in-line Packet Sniffer, and implement a C++ Dijkstra Shortest Path First (SPF) link-cost calculator.

## Theory & Concepts
- **Link-State Routing (OSPFv2):** Every router discovers neighbors via Hello packets (`224.0.0.5`), floods Link-State Advertisements (LSAs) within Area 0, builds an identical Link-State Database (LSDB), and runs Dijkstra's SPF algorithm.
- **OSPF Cost Metric:**
  $$\text{Cost} = \frac{\text{Reference Bandwidth}}{\text{Interface Bandwidth}} = \frac{10^8}{\text{Bandwidth (bps)}}$$
  - `100 Mbps` FastEthernet $\rightarrow$ Cost = `1`
  - `10 Mbps` Ethernet $\rightarrow$ Cost = `10`
  - `1.544 Mbps` T1 Serial $\rightarrow$ Cost = `64`
- **Administrative Distance:** `110`.

## Files in This Experiment
- [cisco_configurations.md](cisco_configurations.md) — Router-by-router OSPFv2 configuration guide with embedded Packet Tracer topologies.
- [connections_and_setup.md](connections_and_setup.md) — Required components, port-to-port wiring, Sniffer setup, and IP addressing table.
- [ospf_cisco_config.txt](ospf_cisco_config.txt) — Ready-to-copy Cisco IOS CLI configurations for `R1`, `R2`, and `R3`.
- [packet_tracer/ass9_ospf.pkt](packet_tracer/ass9_ospf.pkt) — Cisco Packet Tracer topology file.
- [images/](images/) — `ospf_triangle_topology.png`, `ospf_sniffer_topology.png`.

## C++ Code
- [cpp/ospf_cost_calc.cpp](cpp/ospf_cost_calc.cpp) — Computes shortest-path routing table strictly by cumulative **Link Cost** (`10^8 / Bandwidth` or direct cost input) using Dijkstra's algorithm.

### Compile & Run
```powershell
g++ -std=c++11 cpp/ospf_cost_calc.cpp -o ospf_cost_calc.exe
.\ospf_cost_calc.exe
```

### Sample Output
```text
Destination     Total Cost      Shortest Path
------------------------------------------------------------
R0              0               R0
R1              1               R0 -> R1
R2              2               R0 -> R1 -> R2
R3              66              R0 -> R1 -> R2 -> R3
```
