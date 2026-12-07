# Experiment 15: Subnetting & IP Addressing Schemes (Cisco Packet Tracer)

## Objective
Divide base network `192.168.1.0/24` into smaller subnets using **CIDR / VLSM**, configure routers, switches, and PCs from scratch in Cisco Packet Tracer, and verify cross-subnet communication with `ping`:
- **Part A (`/25` Single-Router Setup):** Splits `192.168.1.0/24` into **2 equal `/25` subnets** on `Router0` (matches `subnetting_pt_topology.png`).
- **Part B (`/26` Dual-Router &amp; Router-on-a-Stick Setup):** Splits `192.168.1.0/24` into **4 equal `/26` subnets** (`IT`, `Sales`, `Accounts`, `HR`), built with `Router7` &amp; `Router9` ([ass4_subnetting.pkt](ass4_subnetting.pkt), `subnetting_topology.png`) and `802.1Q` sub-interfaces.

---

## Part A: Single-Router 2-Subnet `/25` Setup (`Router0`)

![Cisco Packet Tracer Subnetting Topology (Part A: Router0 /25)](subnetting_pt_topology.png)

### 1. Subnet Math (`192.168.1.0/24` &rarr; `/25`)
- **Borrowed bits:** `1` bit from host octet &rarr; `2^1 = 2` subnets, `2^7 - 2 = 126` usable hosts each.
- **Subnet Mask:** `255.255.255.128` (block size = `256 - 128 = 128`).

| Subnet | LAN | Network Address | Usable Host Range | Broadcast | Router Gateway Port &amp; IP |
| :---: | :--- | :--- | :--- | :--- | :--- |
| **1** | LAN A (`Switch0`) | `192.168.1.0/25` | `192.168.1.1 – 192.168.1.126` | `192.168.1.127` | `Router0 Gig0/0`: `192.168.1.1` |
| **2** | LAN B (`Switch1`) | `192.168.1.128/25` | `192.168.1.129 – 192.168.1.254` | `192.168.1.255` | `Router0 Gig0/1`: `192.168.1.129` |

### 2. Devices to Place & Exact Port-to-Port Wiring
- **Devices:** `1x 1941 Router` (`Router0`), `2x 2960-24TT Switch` (`Switch0`, `Switch1`), `4x PC-PT` (`PC0`–`PC3`), `6x Copper Straight-Through` cables.

| From Device | Source Port | Cable Type | To Device | Destination Port | Host IPv4 / Mask | Default Gateway |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `PC0` | `FastEthernet0` | **Copper Straight-Through** | `Switch0` | `FastEthernet0/1` | `192.168.1.10 / .128` | `192.168.1.1` |
| `PC1` | `FastEthernet0` | **Copper Straight-Through** | `Switch0` | `FastEthernet0/2` | `192.168.1.11 / .128` | `192.168.1.1` |
| `Switch0` | `FastEthernet0/24` | **Copper Straight-Through** | `Router0` | `GigabitEthernet0/0` | Router: `.1 / 255.255.255.128` | — |
| `Router0` | `GigabitEthernet0/1` | **Copper Straight-Through** | `Switch1` | `FastEthernet0/24` | Router: `.129 / 255.255.255.128` | — |
| `PC2` | `FastEthernet0` | **Copper Straight-Through** | `Switch1` | `FastEthernet0/1` | `192.168.1.140 / .128` | `192.168.1.129` |
| `PC3` | `FastEthernet0` | **Copper Straight-Through** | `Switch1` | `FastEthernet0/2` | `192.168.1.141 / .128` | `192.168.1.129` |

### 3. Step-by-Step PC Settings & `Router0` CLI
1. **PC Desktop &rarr; IP Configuration &rarr; Static:** Enter each PC's exact IP, Subnet Mask `255.255.255.128`, and Default Gateway (`192.168.1.1` for `PC0/PC1`; `192.168.1.129` for `PC2/PC3`). *(Note: Packet Tracer defaults to `255.255.255.0` — you MUST overwrite it with `255.255.255.128`!)*
2. **Switch CLI:** Not needed (VLAN 1 works automatically).
3. **`Router0 -> CLI` (type `no` at initial dialog):**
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
   *(Because both subnets sit directly on `Router0`, no static routes are required!)*

### 4. Verify `/25` Inter-Subnet Ping (`PC0 -> Desktop -> Command Prompt`)
```text
ping 192.168.1.140
```

---

## Part B: 4-Department `/26` Subnetting (`192.168.1.0/24` &rarr; `/26`)

### 1. `/26` Subnet Allocation Table (Mask `255.255.255.192` — 62 Usable Hosts Each)
- **Borrowed bits:** `2` bits &rarr; `2^2 = 4` subnets; block size = `256 - 192 = 64`.

| Subnet | Department | Network Address | Usable Host Range | Broadcast | Default Gateway |
| :---: | :--- | :--- | :--- | :--- | :--- |
| **1** | **IT** | `192.168.1.0/26` | `192.168.1.1 – 192.168.1.62` | `192.168.1.63` | `192.168.1.1` |
| **2** | **Sales** | `192.168.1.64/26` | `192.168.1.65 – 192.168.1.126` | `192.168.1.127` | `192.168.1.65` |
| **3** | **Accounts** | `192.168.1.128/26` | `192.168.1.129 – 192.168.1.190` | `192.168.1.191` | `192.168.1.129` |
| **4** | **HR** | `192.168.1.192/26` | `192.168.1.193 – 192.168.1.254` | `192.168.1.255` | `192.168.1.193` |

---

### Option B1: Dual-Router Static Routing Setup (`Router7` &amp; `Router9` in [ass4_subnetting.pkt](ass4_subnetting.pkt))

![Cisco Packet Tracer Dual-Router Subnetting Topology (Part B: Router7 & Router9 /26)](subnetting_topology.png)

#### Exact Wiring & IP Table
| From Device | Source Port | Cable Type | To Device | Destination Port | IPv4 / Mask |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `PC0`, `PC4` | `Fa0` | **Copper Straight-Through** | `Switch3` | `Fa0/1`, `Fa0/2` | `192.168.1.2`, `.3` / `255.255.255.192` (GW `.1`) |
| `Switch3` | `Fa0/24` | **Copper Straight-Through** | `Router7` (`2911`) | `GigabitEthernet0/0` | `Router7`: `192.168.1.1 / 255.255.255.192` |
| `Router7` | `GigabitEthernet0/1` | **Copper Cross-Over** | `Router9` (`2911`) | `GigabitEthernet0/1` | Transit `/30`: `192.168.1.129` &harr; `.130` (`255.255.255.252`) |
| `Router9` | `GigabitEthernet0/0` | **Copper Straight-Through** | `Switch0` | `Fa0/24` | `Router9`: `192.168.1.65 / 255.255.255.192` |
| `PC5`, `PC6` | `Fa0` | **Copper Straight-Through** | `Switch0` | `Fa0/1`, `Fa0/2` | `192.168.1.66`, `.67` / `255.255.255.192` (GW `.65`) |

#### Step-by-Step `Router7` & `Router9` CLI (Static Routes Included)
- **`Router7 -> CLI`:**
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
- **`Router9 -> CLI`:**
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
- **Verify:** From `PC0` Command Prompt run `ping 192.168.1.66`; on routers run `show ip interface brief` and `show ip route` (look for `S` static route).

---

### Option B2: Router-on-a-Stick (`802.1Q` Trunking for All 4 `/26` Departments)

Splits one physical router trunk port (`GigabitEthernet0/0/0`) into 4 tagged VLAN sub-interfaces (`.10`, `.20`, `.30`, `.40`), connected to a switch trunk port (`switchport mode trunk`). All complete aligned commands are saved in [subnetting_design.txt](subnetting_design.txt).

```cisco
enable
configure terminal
interface GigabitEthernet0/0/0
 no shutdown
 exit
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
end
write memory
```
