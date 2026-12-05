# Experiment 10: Connections, Required Components & Setup Guide

## 1. Required Components

### Part A: 6-Router RIPv2 Ring Topology (Packet Tracer Screenshots)
| Component | Packet Tracer Model | Quantity | Purpose |
| :--- | :--- | :---: | :--- |
| **Routers** | `2911` (`Router0`–`Router5`) | 6 | Forms a redundant 6-router RIPv2 ring |
| **Switches** | `2960-24TT` (`Switch0`–`Switch5`) | 6 | Connects 4 end-host PCs per LAN segment |
| **End Hosts** | `PC-PT` (`PC0`–`PC23`) | 24 | 4 PCs per router LAN (`192.168.10.0/24` – `192.168.60.0/24`) |
| **Cables** | Copper Straight-Through & Cross-Over | 36 | Straight-Through (`PC` $\leftrightarrow$ `Switch`, `Switch` $\leftrightarrow$ `Router`); Cross-Over (`Router` $\leftrightarrow$ `Router`) |

### Part B: 3-Router OSPF–RIPv2 Mutual Redistribution Topology (ASBR)
| Component | Packet Tracer Model | Quantity | Purpose |
| :--- | :--- | :---: | :--- |
| **Routers** | `2911`/`2811` with `WIC-2T` (`R1`, `R2`, `R3`) | 3 | `R1` (OSPF), `R2` (ASBR bridging OSPF+RIP), `R3` (RIPv2) |
| **End Hosts** | `PC-PT` (`PC1`, `PC2`) | 2 | Tests end-to-end ping across redistributed domains |
| **Cables** | Serial DCE-DTE + Copper Cross-Over | 4 | WAN links (`10.1.1.0/30`, `10.2.2.0/30`) and LAN links |

### C++ RIP Hop-Count Calculator
- C++11 compiler (`g++`) to compile [cpp/rip_hop_calc.cpp](cpp/rip_hop_calc.cpp)

---

## 2. Port-to-Port Connections Table

### A. 6-Router Ring WAN Interconnections (`rip_topology.png`)
| Link | Device A | Port | Cable Type | Device B | Port | Subnet |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| Ring 1–2 | `Router0` | `Gig0/1` | Copper Cross-Over | `Router1` | `Gig0/1` | `10.0.12.0/30` |
| Ring 2–3 | `Router1` | `Gig0/2` | Copper Cross-Over | `Router2` | `Gig0/1` | `10.0.23.0/30` |
| Ring 3–4 | `Router2` | `Gig0/2` | Copper Cross-Over | `Router3` | `Gig0/1` | `10.0.34.0/30` |
| Ring 4–5 | `Router3` | `Gig0/2` | Copper Cross-Over | `Router4` | `Gig0/1` | `10.0.45.0/30` |
| Ring 5–6 | `Router4` | `Gig0/2` | Copper Cross-Over | `Router5` | `Gig0/1` | `10.0.56.0/30` |
| Ring 6–1 | `Router5` | `Gig0/2` | Copper Cross-Over | `Router0` | `Gig0/2` | `10.0.16.0/30` |
| LAN Uplinks | `RouterN` | `Gig0/0` | Copper Straight-Through | `SwitchN` | `Fa0/24` | `192.168.(N+1)0.0/24` |

### B. 3-Router OSPF–RIPv2 ASBR Topology (`ospf_rip_redistribution.txt`)
| Source Device | Port | Cable Type | Destination Device | Port | Routing Domain | Subnet |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `PC1` | `Fa0` | Copper Cross-Over | `R1` | `Fa0/0` | OSPF Area 0 | `192.168.10.0/24` |
| `R1` | `Se0/0/0` (DCE) | Serial DCE | `R2` (ASBR) | `Se0/0/0` (DTE) | OSPF Area 0 | `10.1.1.0/30` |
| `R2` (ASBR) | `Se0/0/1` (DCE) | Serial DCE | `R3` | `Se0/0/1` (DTE) | RIPv2 | `10.2.2.0/30` |
| `R3` | `Fa0/0` | Copper Cross-Over | `PC2` | `Fa0` | RIPv2 | `192.168.20.0/24` |

---

## 3. Step-by-Step Setup Instructions

1. **RIPv2 Setup:** Wire the routers, configure interface IPs and `router rip` (`version 2`, `no auto-summary`) from [rip_configuration.txt](rip_configuration.txt).
2. **Wait for Convergence:** Allow 30 seconds for periodic RIPv2 multicast (`224.0.0.9`) updates to populate all routing tables (or switch to **Simulation** mode and filter `ICMP` + `RIP` as shown in `images/rip_simulation.png`).
3. **Verify RIPv2:** Run `show ip route rip`, `show ip protocols`, and `show ip rip database` on `Router2`.
4. **OSPF–RIP Redistribution Setup:** Apply the `R1`, `R2 (ASBR)`, and `R3` blocks from [ospf_rip_redistribution.txt](ospf_rip_redistribution.txt) and confirm `O E2` routes on `R1` and `R` routes on `R3`.
