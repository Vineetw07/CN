# Experiment 15: Subnetting and IP Addressing Schemes using Cisco Packet Tracer

## Objective
Divide `192.168.1.0/24` into subnets and verify inter-subnet `ping` connectivity in Cisco Packet Tracer across two clear setups:
- **Part A (`/25` Single-Router Setup):** Splits `192.168.1.0/24` into **2 equal `/25` subnets** on `Router0` (matching the course topology screenshot).
- **Part B (`/26` 4-Department Scheme):** Splits `192.168.1.0/24` into **4 equal `/26` subnets** (`IT`, `Sales`, `Accounts`, `HR`), demonstrated with Dual-Router static routing (`Router7`/`Router9` in [ass4_subnetting.pkt](ass4_subnetting.pkt)) and Router-on-a-Stick (`dot1Q`).

---

## Part A: Single-Router 2-Subnet `/25` Setup (`Router0` — Course Topology)

### A.1 Subnet Allocation (`192.168.1.0/24` -> `/25`, Mask `255.255.255.128`, 126 Usable Hosts Each)
| Subnet | Network Address | Usable Host Range | Broadcast | `Router0` Gateway | Sample PC IPs |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 (LAN A) | `192.168.1.0/25` | `192.168.1.1 – 192.168.1.126` | `192.168.1.127` | `192.168.1.1` (`Gig0/0`) | `PC0`: `.10`, `PC1`: `.11` |
| 2 (LAN B) | `192.168.1.128/25` | `192.168.1.129 – 192.168.1.254` | `192.168.1.255` | `192.168.1.129` (`Gig0/1`) | `PC2`: `.140`, `PC3`: `.141` |

### A.2 Components & Port-to-Port Connections (`1941 Router0`, `Switch0`, `Switch1`, `PC0`–`PC3`)
| Source | Port | Cable | Destination | Port |
| :--- | :--- | :--- | :--- | :--- |
| `PC0`, `PC1` | `Fa0` | Copper Straight-Through | `Switch0` | `Fa0/1`, `Fa0/2` |
| `Switch0` | `Fa0/24` | Copper Straight-Through | `Router0` | `Gig0/0` |
| `Router0` | `Gig0/1` | Copper Straight-Through | `Switch1` | `Fa0/24` |
| `PC2`, `PC3` | `Fa0` | Copper Straight-Through | `Switch1` | `Fa0/1`, `Fa0/2` |

![Cisco Packet Tracer Subnetting Topology (Part A: Router0 /25)](subnetting_pt_topology.png)

### A.3 Copy-Paste Cisco IOS Configuration (`Router0`)
Because both `/25` subnets connect directly to `Router0`, no static routes are needed—`Router0` routes packets between `Gig0/0` and `Gig0/1` automatically.

```cisco
enable
configure terminal
hostname Router0
interface GigabitEthernet0/0
 ip address 192.168.1.1 255.255.255.128
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 192.168.1.129 255.255.255.128
 no shutdown
 exit
end
write memory
```

---

## Part B: `/26` 4-Department Subnetting Scheme (`192.168.1.0/24`)

### B.1 CIDR `/26` Subnet Allocation (Mask `255.255.255.192`, 62 Usable Hosts Each)
| Subnet | Department | Network Address | Usable Host Range | Broadcast | Default Gateway |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 | IT | `192.168.1.0/26` | `192.168.1.1 – 192.168.1.62` | `192.168.1.63` | `192.168.1.1` |
| 2 | Sales | `192.168.1.64/26` | `192.168.1.65 – 192.168.1.126` | `192.168.1.127` | `192.168.1.65` |
| 3 | Accounts | `192.168.1.128/26` | `192.168.1.129 – 192.168.1.190` | `192.168.1.191` | `192.168.1.129` |
| 4 | HR | `192.168.1.192/26` | `192.168.1.193 – 192.168.1.254` | `192.168.1.255` | `192.168.1.193` |

### B.2 Option 1 — Dual-Router `/26` Static Routing (`Router7` & `Router9` in [ass4_subnetting.pkt](ass4_subnetting.pkt))
- **Devices:** `2911` (`Router7`, `Router9`), `2960-24TT` (`Switch3` for `PC0`/`PC4` in IT; `Switch0` for `PC5`/`PC6` in Sales).
- **How it works:** `Router7` serves Subnet 1 (`192.168.1.1/26`), `Router9` serves Subnet 2 (`192.168.1.65/26`), and both routers connect over a `/30` point-to-point transit link (`192.168.1.128/30`, `.129` on `Router7` and `.130` on `Router9`) with static `ip route` entries pointing to each other.

![Cisco Packet Tracer Dual-Router Subnetting Topology (Part B: Router7 & Router9 /26)](subnetting_topology.png)

### B.3 Option 2 — Router-on-a-Stick (`802.1Q` Trunking)
Divides one physical router port (`GigabitEthernet0/0/0`) into 4 sub-interfaces (`.10`, `.20`, `.30`, `.40`), one for each `/26` department gateway (`192.168.1.1`, `.65`, `.129`, `.193`).

All aligned copy-paste IOS blocks for **Part A (`Router0` `/25`)** and **Part B (`Router7`/`Router9` `/26` + Router-on-a-Stick)** are in [subnetting_design.txt](subnetting_design.txt).

---

## Verification Commands
- **Router CLI:** `show ip interface brief` and `show ip route`
- **Part A (`Router0` `/25`) PC Ping:**
  ```text
  C:\> ping 192.168.1.140
  ```
- **Part B (`Router7`/`Router9` `/26`) PC Ping:**
  ```text
  C:\> ping 192.168.1.66
  ```
