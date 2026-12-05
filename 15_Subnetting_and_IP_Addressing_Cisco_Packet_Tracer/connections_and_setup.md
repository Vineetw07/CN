# Experiment 15: Connections, Required Components & Setup Guide

## 1. Required Components (Cisco Packet Tracer)

| Component | Packet Tracer Model | Quantity | Role in Topology |
| :--- | :--- | :---: | :--- |
| **Routers** | `2911` (`Router7`, `Router9`) | 2 | Inter-subnet Layer 3 routing between `/26` LANs |
| **Switches** | `2960-24TT` (`Switch3`, `Switch0`) | 2 | Access switches for each `/26` subnet |
| **End Hosts (PCs)** | `PC-PT` (`PC0`, `PC4`, `PC5`, `PC6`) | 4 | Two hosts per subnet verifying intra- and inter-subnet reachability |
| **Cables** | Copper Straight-Through & Cross-Over | 7 | Straight-Through (`PC` $\leftrightarrow$ `Switch`, `Switch` $\leftrightarrow$ `Router`); Cross-Over (`Router7` $\leftrightarrow$ `Router9`) |

---

## 2. Port-to-Port Connections Table (`subnetting_topology.png`)

| Source Device | Source Port | Cable Type | Destination Device | Destination Port | Subnet |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `PC0` | `FastEthernet0` | Copper Straight-Through | `Switch3` | `FastEthernet0/1` | `192.168.1.0/26` |
| `PC4` | `FastEthernet0` | Copper Straight-Through | `Switch3` | `FastEthernet0/2` | `192.168.1.0/26` |
| `Switch3` | `FastEthernet0/24` | Copper Straight-Through | `Router7` | `GigabitEthernet0/0` | `192.168.1.0/26` |
| `Router7` | `GigabitEthernet0/1` | Copper Cross-Over | `Router9` | `GigabitEthernet0/1` | `192.168.1.128/30` |
| `Router9` | `GigabitEthernet0/0` | Copper Straight-Through | `Switch0` | `FastEthernet0/24` | `192.168.1.64/26` |
| `PC5` | `FastEthernet0` | Copper Straight-Through | `Switch0` | `FastEthernet0/1` | `192.168.1.64/26` |
| `PC6` | `FastEthernet0` | Copper Straight-Through | `Switch0` | `FastEthernet0/2` | `192.168.1.64/26` |

---

## 3. IP Addressing Table (`/26` CIDR Allocation)

| Device | Interface | IPv4 Address | Subnet Mask | Default Gateway |
| :--- | :--- | :--- | :--- | :--- |
| `Router7` | `GigabitEthernet0/0` | `192.168.1.1` | `255.255.255.192` | — |
| `Router7` | `GigabitEthernet0/1` | `192.168.1.129` | `255.255.255.252` | — |
| `PC0` | `FastEthernet0` | `192.168.1.2` | `255.255.255.192` | `192.168.1.1` |
| `PC4` | `FastEthernet0` | `192.168.1.3` | `255.255.255.192` | `192.168.1.1` |
| `Router9` | `GigabitEthernet0/0` | `192.168.1.65` | `255.255.255.192` | — |
| `Router9` | `GigabitEthernet0/1` | `192.168.1.130` | `255.255.255.252` | — |
| `PC5` | `FastEthernet0` | `192.168.1.66` | `255.255.255.192` | `192.168.1.65` |
| `PC6` | `FastEthernet0` | `192.168.1.67` | `255.255.255.192` | `192.168.1.65` |

---

## 4. Step-by-Step Setup Instructions

1. Open [packet_tracer/ass4_subnetting.pkt](packet_tracer/ass4_subnetting.pkt) in Cisco Packet Tracer or assemble the dual-router topology above.
2. Assign the `/26` IP addresses, `255.255.255.192` subnet masks, and respective default gateways to `PC0`, `PC4`, `PC5`, and `PC6`.
3. Paste the `Router7` and `Router9` CLI blocks from [subnetting_design.txt](subnetting_design.txt).
4. Verify cross-subnet routing by running `ping 192.168.1.66` from `PC0`'s Command Prompt.
