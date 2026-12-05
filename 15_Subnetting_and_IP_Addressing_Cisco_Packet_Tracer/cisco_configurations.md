# Experiment 15: Subnetting & Cisco Packet Tracer Configurations

> For full hardware inventory, port-to-port wiring, and IP tables, see [connections_and_setup.md](connections_and_setup.md).

---

## Topology Overview

![Cisco Packet Tracer Subnetting Topology](images/subnetting_topology.png)

---

## 1. CIDR `/26` Subnetting Plan (`192.168.1.0/24`)

Borrowing `2` host bits yields $2^2 = 4$ subnets with $2^6 - 2 = 62$ usable host addresses per subnet and subnet mask `255.255.255.192`:

| Subnet | Department | Network Address | Usable Host Range | Broadcast | Gateway |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 | IT | `192.168.1.0/26` | `192.168.1.1 – 192.168.1.62` | `192.168.1.63` | `192.168.1.1` |
| 2 | Sales | `192.168.1.64/26` | `192.168.1.65 – 192.168.1.126` | `192.168.1.127` | `192.168.1.65` |
| 3 | Accounts | `192.168.1.128/26` | `192.168.1.129 – 192.168.1.190` | `192.168.1.191` | `192.168.1.129` |
| 4 | HR | `192.168.1.192/26` | `192.168.1.193 – 192.168.1.254` | `192.168.1.255` | `192.168.1.193` |

---

## 2. Dual-Router Subnet Configuration (`Router7` & `Router9`)

### Use & Logic
- `Router7` serves Subnet 1 (`192.168.1.0/26`) and `Router9` serves Subnet 2 (`192.168.1.64/26`).
- A `/30` transit link (`192.168.1.128/30`) connects `Router7 Gig0/1` to `Router9 Gig0/1`, and static routes (`ip route`) teach each router how to reach the remote `/26` subnet.

### Copy-Paste IOS Configuration (`Router7`)
```cisco
enable
configure terminal
hostname Router7
interface GigabitEthernet0/0
 ip address 192.168.1.1 255.255.255.192
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 192.168.1.129 255.255.255.252
 no shutdown
 exit
ip route 192.168.1.64 255.255.255.192 192.168.1.130
end
write memory
```

### Copy-Paste IOS Configuration (`Router9`)
```cisco
enable
configure terminal
hostname Router9
interface GigabitEthernet0/0
 ip address 192.168.1.65 255.255.255.192
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 192.168.1.130 255.255.255.252
 no shutdown
 exit
ip route 192.168.1.0 255.255.255.192 192.168.1.129
end
write memory
```

---

## 3. Router-on-a-Stick (`802.1Q` Sub-Interfaces) Alternative

### Use & Logic
- Hosts all four `/26` subnets on a single router physical trunk (`GigabitEthernet0/0/0`) using `encapsulation dot1Q <vlan-id>` sub-interfaces.

```cisco
enable
configure terminal
interface GigabitEthernet0/0/0.10
 encapsulation dot1Q 10
 ip address 192.168.1.1 255.255.255.192
 exit
interface GigabitEthernet0/0/0.20
 encapsulation dot1Q 20
 ip address 192.168.1.65 255.255.255.192
 exit
interface GigabitEthernet0/0/0.30
 encapsulation dot1Q 30
 ip address 192.168.1.129 255.255.255.192
 exit
interface GigabitEthernet0/0/0.40
 encapsulation dot1Q 40
 ip address 192.168.1.193 255.255.255.192
 exit
interface GigabitEthernet0/0/0
 no shutdown
 exit
end
write memory
```

---

## 4. Connections & Required Components Summary

- **Devices:** `2x Cisco 2911` (`Router7`, `Router9`), `2x 2960-24TT` (`Switch3`, `Switch0`), `4x PC-PT` (`PC0`, `PC4`, `PC5`, `PC6`).
- **Packet Tracer File:** [packet_tracer/ass4_subnetting.pkt](packet_tracer/ass4_subnetting.pkt).
- Detailed port wiring and setup steps are in [connections_and_setup.md](connections_and_setup.md).
