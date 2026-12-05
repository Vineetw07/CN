# Experiment 3: Cisco IOS Configurations & Port Assignment Walkthrough

> For complete hardware inventory, port-to-port wiring, and IP addressing tables, see [connections_and_setup.md](connections_and_setup.md).

---

## Topology Overview

![Cisco Packet Tracer Switch and Router Topology](images/switch_router_topology.png)

---

## 1. Switch0 Port Assignment (Default VLAN 1 Lab Setup)

### Use & Logic
- **Purpose:** Explicitly bind switch interfaces `FastEthernet0/1` (`PC0`), `FastEthernet0/2` (`PC1`), and `FastEthernet0/24` (`Router1`) as access ports in VLAN 1 and bring them online.
- **Logic:**
  - `switchport mode access` disables Dynamic Trunking Protocol (DTP) negotiation and locks the port as an end-device access port.
  - `switchport access vlan 1` assigns the interface to VLAN 1.
  - `no shutdown` ensures the interface is administratively enabled.

### Copy-Paste IOS Configuration (`Switch0`)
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

### Verification (`Switch0`)
```cisco
show interfaces status
show vlan brief
```
![Switch0 IOS CLI Configuration and Interfaces Status](images/switch_cli.png)

---

## 2. Switch0 Custom VLAN (`VLAN 10`) & Trunk Port Assignment

### Use & Logic
- **Purpose:** Partition the switch into a dedicated broadcast domain (`VLAN 10` — `IT_Dept`) and configure a trunk uplink to carry tagged IEEE 802.1Q traffic for multiple VLANs.
- **Logic:**
  - `vlan 10` creates VLAN 10 in the VLAN database; `name IT_Dept` labels it for administrative clarity.
  - `switchport access vlan 10` places `Fa0/1` exclusively into `IT_Dept`'s broadcast domain.
  - `switchport mode trunk` configures `Gig0/1` (or `Fa0/24`) to append 4-byte 802.1Q VLAN tags so a router/switch uplink can carry multiple VLANs over one physical link.

### Copy-Paste IOS Configuration (`Switch0` VLAN + Trunk)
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

---

## 3. Router1 Default Gateway Configuration

### Use & Logic
- **Purpose:** Configure `Router1` (`GigabitEthernet0/0`) with IP `192.168.1.254/24` so LAN hosts (`PC0`, `PC1`) have an active Layer 3 default gateway.
- **Logic:** Cisco router interfaces start administratively `down` by default. Assigning an IP address and executing `no shutdown` transitions both **Status** and **Protocol** to `up`.

### Copy-Paste IOS Configuration (`Router1`)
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

### Verification (`Router1`)
```cisco
show ip interface brief
```
![Router1 IOS CLI IP Configuration](images/router_cli.png)

---

## 4. End-Host Ping Verification (`PC0`)

### Use & Logic
- `ping 192.168.1.2` tests Layer 2 switching across `Switch0` between `PC0` and `PC1` (TTL = 128 for Windows/PC-PT).
- `ping 192.168.1.254` tests Layer 3 gateway reachability across `Switch0` `Fa0/24` to `Router1` `Gig0/0` (TTL = 255 for Cisco IOS).

### Copy-Paste Commands (`PC0` Command Prompt)
```text
ping 192.168.1.2
ping 192.168.1.254
```
![PC0 Ping Verification Output](images/ping_cli.png)

---

## 5. Connections & Required Components Summary

- **Devices:** `1941` (`Router1`), `2960-24TT` (`Switch0`), `PC-PT` (`PC0`, `PC1`).
- **Wiring (Copper Straight-Through):** `PC0 Fa0` $\leftrightarrow$ `Switch0 Fa0/1`, `PC1 Fa0` $\leftrightarrow$ `Switch0 Fa0/2`, `Switch0 Fa0/24` $\leftrightarrow$ `Router1 Gig0/0`.
- Full cabling, component specs, and step-by-step setup are in [connections_and_setup.md](connections_and_setup.md).
