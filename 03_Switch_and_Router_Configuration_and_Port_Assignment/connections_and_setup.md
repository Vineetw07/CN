# Experiment 3: Connections, Required Components & Setup Guide

## 1. Required Components (Cisco Packet Tracer)

| Component | Packet Tracer Model | Quantity | Role in Topology |
| :--- | :--- | :---: | :--- |
| **Router** | `1941` (`Router1`) | 1 | Layer 3 Default Gateway (`192.168.1.254/24`) for the LAN |
| **Layer 2 Switch** | `2960-24TT` (`Switch0`) | 1 | Layer 2 port switching and VLAN port assignment |
| **End Hosts (PCs)** | `PC-PT` (`PC0`, `PC1`) | 2 | LAN hosts verifying peer-to-peer and gateway connectivity |
| **Ethernet Cable** | Copper Straight-Through | 3 | Connects PCs to Switch and Switch to Router (unlike devices) |

---

## 2. Port-to-Port Connections Table

| Source Device | Source Port | Cable Type | Destination Device | Destination Port | Link Purpose |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `PC0` | `FastEthernet0` | Copper Straight-Through | `Switch0` | `FastEthernet0/1` | Host access link |
| `PC1` | `FastEthernet0` | Copper Straight-Through | `Switch0` | `FastEthernet0/2` | Host access link |
| `Switch0` | `FastEthernet0/24` | Copper Straight-Through | `Router1` | `GigabitEthernet0/0` | Uplink to Default Gateway |

> **Note:** For the multi-VLAN trunking variant, `Switch0 GigabitEthernet0/1` (or `FastEthernet0/24`) connects to `Router1 GigabitEthernet0/0` in trunk mode (`switchport mode trunk`).

---

## 3. IP Addressing Table

| Device | Interface | IPv4 Address | Subnet Mask | Default Gateway |
| :--- | :--- | :--- | :--- | :--- |
| `Router1` | `GigabitEthernet0/0` | `192.168.1.254` | `255.255.255.0` | N/A (Router) |
| `PC0` | `FastEthernet0` | `192.168.1.1` | `255.255.255.0` | `192.168.1.254` |
| `PC1` | `FastEthernet0` | `192.168.1.2` | `255.255.255.0` | `192.168.1.254` |

---

## 4. Step-by-Step Setup Instructions

1. **Assemble Hardware Topology:**
   - Place `1941` (`Router1`), `2960-24TT` (`Switch0`), `PC0`, and `PC1`.
   - Wire `PC0 Fa0` $\rightarrow$ `Switch0 Fa0/1`, `PC1 Fa0` $\rightarrow$ `Switch0 Fa0/2`, and `Switch0 Fa0/24` $\rightarrow$ `Router1 Gig0/0` using **Copper Straight-Through** cables.
2. **Assign Static Host IPs:**
   - On `PC0`: **Desktop $\rightarrow$ IP Configuration** $\rightarrow$ IP `192.168.1.1`, Mask `255.255.255.0`, Gateway `192.168.1.254`.
   - On `PC1`: **Desktop $\rightarrow$ IP Configuration** $\rightarrow$ IP `192.168.1.2`, Mask `255.255.255.0`, Gateway `192.168.1.254`.
3. **Configure `Switch0` via IOS CLI:**
   - Open `Switch0` $\rightarrow$ **CLI** tab and paste the Switch0 configuration block from [switch_router_config.txt](switch_router_config.txt).
4. **Configure `Router1` via IOS CLI:**
   - Open `Router1` $\rightarrow$ **CLI** tab (answer `no` if asked `Continue with configuration dialog?`) and paste the Router1 configuration block from [switch_router_config.txt](switch_router_config.txt).
5. **Verify Connectivity:**
   - Wait for all switch-to-router link lights to turn green (or press Fast Forward Time in Packet Tracer).
   - Open `PC0` $\rightarrow$ **Desktop $\rightarrow$ Command Prompt** and run `ping 192.168.1.2` and `ping 192.168.1.254`.
