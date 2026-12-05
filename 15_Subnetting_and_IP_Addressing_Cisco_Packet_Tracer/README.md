# Experiment 15: Subnetting and IP Addressing Schemes using Cisco Packet Tracer

## Objective
Design a CIDR `/26` IPv4 subnetting scheme dividing `192.168.1.0/24` into 4 equal subnetworks, implement inter-subnet routing in Cisco Packet Tracer, and verify end-to-end communication across subnets.

## Theory & Concepts
- **CIDR & Subnetting:** Borrowing $k$ host bits produces $2^k$ subnets, each containing $2^{h} - 2$ usable host addresses.
- **For `/26` (`255.255.255.192`):** 2 borrowed bits $\rightarrow$ 4 subnets, block size `64`, `62` usable host IPs per subnet.
- **Inter-Subnet Routing:** Achieved either via dedicated router interfaces + static/dynamic routes (dual-router topology) or via Router-on-a-Stick (`802.1Q` trunk sub-interfaces).

## Files in This Experiment
- [cisco_configurations.md](cisco_configurations.md) — Subnet plan, CLI walkthrough, and embedded topology screenshot.
- [connections_and_setup.md](connections_and_setup.md) — Required components, port-to-port wiring, IP addressing table, and setup instructions.
- [subnetting_design.txt](subnetting_design.txt) — Copy-pasteable CIDR table and Cisco IOS CLI configurations.
- [packet_tracer/ass4_subnetting.pkt](packet_tracer/ass4_subnetting.pkt) — Cisco Packet Tracer topology file.
- [images/subnetting_topology.png](images/subnetting_topology.png) — Subnetting topology screenshot.
