# Experiment 3: Switch & Router Configuration and Port Assignment

## Objective
Configure a Cisco `2960-24TT` switch (`Switch0`) and a Cisco `1941` router (`Router1`) in Cisco Packet Tracer, perform switch port assignment (access/VLAN and trunk modes), assign the default gateway IP, and verify connectivity.

---

## 1. Connections, Required Components & Setup

### Required Components (Cisco Packet Tracer)
| Component | Model | Qty | Role |
| :--- | :--- | :---: | :--- |
| **Router** | `1941` (`Router1`) | 1 | Layer 3 Default Gateway (`192.168.1.254/24`) |
| **Layer 2 Switch** | `2960-24TT` (`Switch0`) | 1 | Access switching & VLAN port assignment |
| **End Hosts** | `PC-PT` (`PC0`, `PC1`) | 2 | LAN workstations |
| **Cable** | Copper Straight-Through | 3 | `PC` $\leftrightarrow$ `Switch` and `Switch` $\leftrightarrow$ `Router` |

### Port-to-Port Connections & IP Addressing Table
| Source Device | Source Port | Cable Type | Destination Device | Destination Port | Device IP / Mask / GW |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `PC0` | `FastEthernet0` | Copper Straight-Through | `Switch0` | `FastEthernet0/1` | `192.168.1.1 /24`, GW `.254` |
| `PC1` | `FastEthernet0` | Copper Straight-Through | `Switch0` | `FastEthernet0/2` | `192.168.1.2 /24`, GW `.254` |
| `Switch0` | `FastEthernet0/24` | Copper Straight-Through | `Router1` | `GigabitEthernet0/0` | Router `192.168.1.254 /24` |

### Topology Overview
![Cisco Packet Tracer Switch and Router Topology](switch_router_topology.png)

---

## 2. Copy-Paste Cisco IOS & Host CLI Configurations

All commands are also saved in [switch_router_config.txt](switch_router_config.txt).

### A. `Switch0` Port Assignment (Default VLAN 1 Lab Setup)
**Use & Logic:** Explicitly configures `Fa0/1` (`PC0`), `Fa0/2` (`PC1`), and `Fa0/24` (`Router1` uplink) as non-trunking access ports in VLAN 1 and activates them with `no shutdown`.
```cisco
enable
configure terminal
hostname Switch0
interface fastEthernet 0/1
 switchport mode access
 switchport access vlan 1
 no shutdown
 exit
interface fastEthernet 0/2
 switchport mode access
 switchport access vlan 1
 no shutdown
 exit
interface fastEthernet 0/24
 switchport mode access
 switchport access vlan 1
 no shutdown
 exit
end
write memory
```
![Switch0 IOS CLI Configuration](switch_cli.png)

### B. `Switch0` VLAN 10 (`IT_Dept`) & Trunk Port Assignment
**Use & Logic:** Creates an isolated broadcast domain (`vlan 10`), binds `Fa0/1` to it, and sets `GigabitEthernet0/1` as an IEEE 802.1Q trunk port to multiplex tagged VLAN traffic to an upstream router/switch.
```cisco
enable
configure terminal
hostname Switch0
vlan 10
 name IT_Dept
 exit
interface FastEthernet0/1
 switchport mode access
 switchport access vlan 10
 no shutdown
 exit
interface GigabitEthernet0/1
 switchport mode trunk
 no shutdown
 exit
end
write memory
```

### C. `Router1` Default Gateway Configuration
**Use & Logic:** Assigns `192.168.1.254/24` to `GigabitEthernet0/0` and enables the interface (`no shutdown`) so hosts can reach their default gateway.
```cisco
enable
configure terminal
hostname Router1
interface gigabitEthernet 0/0
 ip address 192.168.1.254 255.255.255.0
 no shutdown
 exit
end
write memory
```
![Router1 IOS CLI Configuration](router_cli.png)

### D. Verification & Host Ping Commands
**Use & Logic:** Verifies switch port VLAN status (`show interfaces status`), router interface status (`show ip interface brief`), and end-host Layer 2/Layer 3 reachability (`ping 192.168.1.2` and `ping 192.168.1.254`).
```cisco
show interfaces status
show vlan brief
show ip interface brief
```
```text
ping 192.168.1.2
ping 192.168.1.254
```
![Host Command Prompt Ping Verification](ping_cli.png)
