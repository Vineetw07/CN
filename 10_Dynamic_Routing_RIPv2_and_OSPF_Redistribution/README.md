# Experiment 10: Dynamic Routing via RIPv2 & OSPF–RIP Mutual Redistribution

## Objective
Configure Routing Information Protocol version 2 (RIPv2) in Cisco Packet Tracer, demonstrate mutual route redistribution between OSPF and RIPv2 via an ASBR, and implement a C++ Bellman-Ford hop-count shortest path calculator.

## Theory & Concepts
- **RIPv2 (Distance-Vector):** Uses the Bellman-Ford algorithm with **Hop Count** (`1–15` reachable, `16` = infinity/unreachable) as its sole metric and exchanges updates every `30 s` on multicast `224.0.0.9`.
- **Mutual Redistribution:** An ASBR (`R2`) runs both `router ospf 1` and `router rip`, translating routes between domains with explicit seed metrics (`redistribute rip metric 20 subnets` and `redistribute ospf 1 metric 2`).

## Files in This Experiment
- [cisco_configurations.md](cisco_configurations.md) — RIPv2 & ASBR redistribution walkthrough with embedded screenshots.
- [connections_and_setup.md](connections_and_setup.md) — Hardware inventory, port-to-port wiring, and setup steps.
- [rip_configuration.txt](rip_configuration.txt) — Copy-pasteable Cisco IOS configurations for RIPv2 topologies.
- [ospf_rip_redistribution.txt](ospf_rip_redistribution.txt) — Copy-pasteable Cisco IOS configurations for OSPF–RIPv2 mutual redistribution.
- [images/](images/) — `rip_topology.png`, `rip_cli.png`, `rip_database_cli.png`, `rip_simulation.png`.

## C++ Code
- [cpp/rip_hop_calc.cpp](cpp/rip_hop_calc.cpp) — Calculates shortest paths strictly by **Hop Count** (highlighting unreachable nodes at metric `16`).

### Compile & Run
```powershell
g++ -std=c++11 cpp/rip_hop_calc.cpp -o rip_hop_calc.exe
.\rip_hop_calc.exe
```
