# Experiment 3: Switch & Router Configuration and Port Assignment (Cisco Packet Tracer)

## Objective
Build a LAN topology in Cisco Packet Tracer with a **Cisco 1941 Router (`Router1`)**, a **Cisco 2960-24TT Switch (`Switch0`)**, and two PCs (`PC0`, `PC1`). Configure switch port modes (`access` / `VLAN` / `trunk`) via `Switch0`'s CLI, configure the Default Gateway (`192.168.1.254/24`) via `Router1`'s CLI, and verify end-to-end connectivity.

![Cisco Packet Tracer Switch and Router Topology](switch_router_topology.png)

---

## 1. Devices to Place on Canvas (Bottom-Left Palette)
| Category in Packet Tracer | Model | Device Name | Qty | Role |
| :--- | :--- | :--- | :---: | :--- |
| **Network Devices &rarr; Routers** | `1941` | `Router1` | 1 | Layer 3 Default Gateway (`192.168.1.254/24`) |
| **Network Devices &rarr; Switches** | `2960-24TT` | `Switch0` | 1 | Layer 2 Switch managing access ports and VLAN membership |
| **End Devices** | `PC-PT` | `PC0`, `PC1` | 2 | End hosts sharing subnet `192.168.1.0/24` |
| **Connections** | **Copper Straight-Through** | — | 3 | Connects unlike devices (`PC &harr; Switch` and `Switch &harr; Router`) |

---

## 2. Exact Port-to-Port Wiring & IP Plan
| From Device | Source Port | Cable Type | To Device | Destination Port | Host IPv4 / Mask | Default Gateway |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `PC0` | `FastEthernet0` | **Copper Straight-Through** | `Switch0` | `FastEthernet0/1` | `192.168.1.1 / 255.255.255.0` | `192.168.1.254` |
| `PC1` | `FastEthernet0` | **Copper Straight-Through** | `Switch0` | `FastEthernet0/2` | `192.168.1.2 / 255.255.255.0` | `192.168.1.254` |
| `Switch0` | `FastEthernet0/24` | **Copper Straight-Through** | `Router1` | `GigabitEthernet0/0` | Router: `192.168.1.254 / 255.255.255.0` | — |

> **Why red triangles appear between `Switch0` and `Router1` initially:** Router interfaces are **administratively shut down** by default. They stay red until you enter `Router1` CLI and run `no shutdown`.

---

## 3. Step 1 — Set Static IPs & Default Gateway on PCs (GUI)
1. Click **`PC0`** &rarr; **Desktop** &rarr; **IP Configuration** &rarr; **Static**:
   - **IPv4 Address:** `192.168.1.1`
   - **Subnet Mask:** `255.255.255.0`
   - **Default Gateway:** `192.168.1.254`
2. Click **`PC1`** &rarr; **Desktop** &rarr; **IP Configuration** &rarr; **Static**:
   - **IPv4 Address:** `192.168.1.2`
   - **Subnet Mask:** `255.255.255.0`
   - **Default Gateway:** `192.168.1.254`

---

## 4. Step 2 — Configure `Switch0` via IOS CLI

Click **`Switch0`** &rarr; **CLI** tab &rarr; press **Enter** until you see `Switch>`. Paste or type the exact commands below:

### Option A: Default VLAN 1 Access Port Setup (Matches Lab Screenshot)
**Use & Logic:** Sets `Fa0/1` (`PC0`), `Fa0/2` (`PC1`), and `Fa0/24` (`Router1` uplink) explicitly to **access** mode (single-VLAN host mode, no trunk negotiation) inside VLAN `1`, activates them with `no shutdown`, and saves to NVRAM.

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

### Option B: Optional VLAN 10 (`IT_Dept`) & Trunk Port Assignment
**Use & Logic:** If asked to demonstrate VLAN segmentation and trunking, create `vlan 10`, assign `Fa0/1` to it, and set an uplink port (e.g., `GigabitEthernet0/1` or `FastEthernet0/24`) as an IEEE **802.1Q trunk** so multiple VLANs can cross one cable.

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

## 5. Step 3 — Configure `Router1` via IOS CLI

Click **`Router1`** &rarr; **CLI** tab. If prompted `Would you like to enter the initial configuration dialog? [yes/no]:`, type **`no`** and press **Enter** until `Router>`.

**Use & Logic:** Moves to `GigabitEthernet0/0` (the port wired to `Switch0 Fa0/24`), assigns the LAN's Default Gateway IP `192.168.1.254/24`, and runs `no shutdown` so the link triangles turn **green** (`up/up`).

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

> **Note:** Type `end` only while inside `(config)#` or `(config-if)#` mode (if typed at `Router#`, IOS tries DNS lookup `Translating "end"...`).

![Router1 IOS CLI Configuration](router_cli.png)

---

## 6. Step 4 — Verification Commands & Ping Output

All commands are saved in [switch_router_config.txt](switch_router_config.txt).

1. **In `Switch0` CLI (`Switch0#`):** Verify all wired ports show `connected` in VLAN `1`:
   ```cisco
   show interfaces status
   show vlan brief
   ```
2. **In `Router1` CLI (`Router1#`):** Confirm `GigabitEthernet0/0` is `192.168.1.254` with `Status = up` and `Protocol = up`:
   ```cisco
   show ip interface brief
   ```
3. **In `PC0` &rarr; Desktop &rarr; Command Prompt (`C:\>`):** Ping both peer `PC1` (`TTL=128`) and gateway `Router1` (`TTL=255`):
   ```text
   ping 192.168.1.2
   ping 192.168.1.254
   ```

![Host Command Prompt Ping Verification](ping_cli.png)
