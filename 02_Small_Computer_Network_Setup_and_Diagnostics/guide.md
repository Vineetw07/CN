# Experiment 2: Small Computer Network Setup & Diagnostics (Cisco Packet Tracer)

## Objective
Build two small LANs from scratch in Cisco Packet Tracer — a **Wired Ethernet LAN** and a **Wireless 802.11 LAN** — assign static IPv4 addresses in PC settings, verify connectivity with `ping` and Simple PDUs, and run standard OS diagnostic commands (`ipconfig`, `ping`, `arp`, `netstat`, `nslookup`, `tracert`).

---

## Part A: Wired LAN Topology Setup

![Wired Network Setup and Ping Verification](wired_topology.png)

### 1. Devices to Drag onto Canvas (Bottom-Left Palette)
| Category in Packet Tracer | Sub-Category / Model | Label | Qty | Purpose |
| :--- | :--- | :--- | :---: | :--- |
| **Network Devices** | **Switches** &rarr; `2960-24TT` | `Switch0` | 1 | Layer 2 Ethernet switch connecting wired PCs in the same LAN |
| **End Devices** | **End Devices** &rarr; `PC-PT` | `PC0`, `PC1` | 2 | End hosts used to test wired communication |
| **Connections** | **Copper Straight-Through** (solid black line) | — | 2 | Required when connecting *unlike* devices (`PC` &harr; `Switch`) |

### 2. Exact Port-to-Port Wiring & IP Addressing
| From Device | Source Port | Cable Type | To Device | Destination Port | IPv4 Address | Subnet Mask |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `PC0` | `FastEthernet0` | **Copper Straight-Through** | `Switch0` | `FastEthernet0/1` | `192.168.1.1` | `255.255.255.0` |
| `PC1` | `FastEthernet0` | **Copper Straight-Through** | `Switch0` | `FastEthernet0/2` | `192.168.1.2` | `255.255.255.0` |

> **Wait ~30 Seconds for Green Link Dots:** Amber/orange dots on `Switch0` mean Spanning Tree Protocol (STP) is checking for loops. Click **Fast Forward Time (`Alt+D`)** in the bottom toolbar to make both links turn green immediately.

### 3. Step-by-Step PC Settings (GUI Configuration — No Router/Switch CLI Needed)
1. Click **`PC0`** &rarr; open the **Desktop** tab &rarr; click **IP Configuration**.
2. Keep **Static** selected and enter:
   - **IPv4 Address:** `192.168.1.1`
   - **Subnet Mask:** `255.255.255.0` (leave Default Gateway empty since there is no router).
3. Close **IP Configuration** (saves automatically).
4. Repeat on **`PC1`** &rarr; **Desktop** &rarr; **IP Configuration** &rarr; **Static**:
   - **IPv4 Address:** `192.168.1.2`
   - **Subnet Mask:** `255.255.255.0`

### 4. How to Test & Verify Wired Ping
- **Method 1 (Command Prompt):**
  1. Click **`PC0`** &rarr; **Desktop** &rarr; **Command Prompt**.
  2. Run the commands below and verify 4 replies (`0% loss`, `TTL=128`):
     ```text
     ipconfig
     ping 192.168.1.2
     arp -a
     ```
  - **What each checks:** `ipconfig` confirms `PC0` holds `192.168.1.1`; `ping` sends 4 ICMP Echo Requests through `Switch0`; `arp -a` confirms `192.168.1.2` resolved to `PC1`'s MAC address.
- **Method 2 (Visual Packet PDU Test):**
  1. Click **Add Simple PDU** (closed envelope icon `P` on the right/top bar).
  2. Click **`PC0`**, then click **`PC1`**.
  3. Look at the bottom-right **PDU List Window**: **Last Status** must say **`Successful`**.

---

## Part B: Wireless 802.11 LAN Topology Setup

![Wireless Network Setup and Ping Verification](wireless_topology.png)

### 1. Devices to Drag onto Canvas
| Category in Packet Tracer | Sub-Category / Model | Label | Qty | Purpose |
| :--- | :--- | :--- | :---: | :--- |
| **Network Devices** | **Wireless Devices** &rarr; `AccessPoint-PT` | `Access Point0` | 1 | Bridges IEEE `802.11` wireless frames across clients |
| **End Devices** | **End Devices** &rarr; `TabletPC-PT` | `Tablet PC0`, `Tablet PC1` | 2 | Wi-Fi hosts with built-in `Wireless0` interface |

### 2. Connection & Addressing Plan
| Device | Interface | Wireless Link / SSID | IPv4 Address | Subnet Mask |
| :--- | :--- | :--- | :--- | :--- |
| `Access Point0` | `Port 1` | `SSID: Default` (Authentication: `Disabled`) | *(No IP needed — Layer 2 bridge)* | — |
| `Tablet PC0` | `Wireless0` | Associates to `Access Point0` (`SSID: Default`) | `192.168.2.1` | `255.255.255.0` |
| `Tablet PC1` | `Wireless0` | Associates to `Access Point0` (`SSID: Default`) | `192.168.2.2` | `255.255.255.0` |

> **Important:** `AccessPoint-PT` and `TabletPC-PT` use **Default** SSID out of the box, so dashed radio waves appear automatically once placed nearby. Do **not** plug any copper cable between them.

### 3. Step-by-Step Tablet Configuration & Ping Verification
1. Click **`Tablet PC0`** &rarr; **Config** tab &rarr; **Wireless0** (left sidebar) &rarr; confirm **Port Status** is `On` and **SSID** is `Default`.
2. Switch to **Desktop** tab &rarr; **IP Configuration** &rarr; **Static**:
   - **IPv4 Address:** `192.168.2.1`
   - **Subnet Mask:** `255.255.255.0`
3. Click **`Tablet PC1`** &rarr; **Desktop** &rarr; **IP Configuration** &rarr; **Static**:
   - **IPv4 Address:** `192.168.2.2`
   - **Subnet Mask:** `255.255.255.0`
4. Open **`Tablet PC0`** &rarr; **Desktop** &rarr; **Command Prompt** and verify:
   ```text
   ipconfig
   ping 192.168.2.2
   arp -a
   ```

---

## Part C: Windows Host Diagnostics (Real PC Command Prompt / PowerShell)

All commands are saved in [diagnostics_commands.txt](diagnostics_commands.txt). Run these on your physical Windows PC to compare live OS diagnostics against Packet Tracer:

```powershell
ipconfig /all              # Full NIC details: IPv4, Subnet Mask, Gateway, DNS, MAC address
ping 192.168.1.1           # Tests ICMP Echo reachability and round-trip latency (ms)
arp -a                     # Displays cached IP-to-MAC address bindings in the local LAN
netstat -an                # Lists active TCP connections and listening TCP/UDP ports
nslookup www.google.com    # Queries your DNS server to translate domain -> IP address
tracert www.google.com     # Prints every Layer 3 router hop along the path (uses ICMP TTL)
```
