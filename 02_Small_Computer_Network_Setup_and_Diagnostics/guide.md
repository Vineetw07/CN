# Experiment 2: Small Computer Network Setup & Networking Diagnostics

## Objective
Build wired and wireless local area networks in Cisco Packet Tracer, configure static IPv4 addressing, verify reachability with `ping`, and run OS network diagnostic commands (`ipconfig`, `ping`, `arp`, `netstat`, `nslookup`, `tracert`).

---

## 1. Connections, Required Components & Setup

### Required Components (Cisco Packet Tracer)
| Topology | Component | Model | Qty | Role |
| :--- | :--- | :--- | :---: | :--- |
| **Wired LAN** | Layer 2 Switch | `2960-24TT` (`Switch0`) | 1 | Switches Ethernet frames via MAC table |
| **Wired LAN** | End Hosts | `PC-PT` (`PC0`, `PC1`) | 2 | Workstations verifying wired ping |
| **Wired LAN** | Ethernet Cable | Copper Straight-Through | 2 | Connects unlike devices (`PC` $\leftrightarrow$ `Switch`) |
| **Wireless LAN** | Access Point | `AccessPoint-PT` (`Access Point0`) | 1 | Bridges 802.11 wireless frames |
| **Wireless LAN** | Wireless Hosts | `TabletPC-PT` (`Tablet PC0`, `Tablet PC1`) | 2 | Wireless clients (`SSID: Default`) |

### Port-to-Port Connections & IP Addressing
| Topology | Source Device | Port | Medium / Cable | Destination Device | Port | IPv4 / Mask |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Wired** | `PC0` | `FastEthernet0` | Copper Straight-Through | `Switch0` | `FastEthernet0/1` | `192.168.1.1 /24` |
| **Wired** | `PC1` | `FastEthernet0` | Copper Straight-Through | `Switch0` | `FastEthernet0/2` | `192.168.1.2 /24` |
| **Wireless** | `Tablet PC0` | `Wireless0` | IEEE 802.11 | `Access Point0` | `SSID: Default` | `192.168.2.1 /24` |
| **Wireless** | `Tablet PC1` | `Wireless0` | IEEE 802.11 | `Access Point0` | `SSID: Default` | `192.168.2.2 /24` |

### Setup Steps
1. Wire `PC0` and `PC1` to `Switch0` (`Fa0/1`, `Fa0/2`) using Copper Straight-Through cables and assign static IPs under **Desktop $\rightarrow$ IP Configuration**.
2. Place `Access Point0` and two `TabletPC-PT` devices; confirm wireless link waves appear and assign static IPs (`192.168.2.1` and `192.168.2.2`).
3. Open **Desktop $\rightarrow$ Command Prompt** on `PC0` and `Tablet PC0` and execute the ping commands below.

---

## 2. Copy-Paste CLI Commands & Logic

All commands are also saved in [diagnostics_commands.txt](diagnostics_commands.txt).

### A. Wired Network Verification (Run on `PC0` Command Prompt)
**Use & Logic:** `ipconfig` confirms the local IPv4 configuration, `ping 192.168.1.2` tests Layer 2 MAC learning on `Switch0` and Layer 3 ICMP echo reachability, and `arp -a` verifies the resolved IP-to-MAC binding.
```text
ipconfig
ping 192.168.1.2
arp -a
```
![Wired Network Setup and Ping Verification](wired_topology.png)

### B. Wireless Network Verification (Run on `Tablet PC0` Command Prompt)
**Use & Logic:** Verifies 802.11 wireless bridging through `Access Point0` between `192.168.2.1` and `192.168.2.2`.
```text
ipconfig
ping 192.168.2.2
arp -a
```
![Wireless Network Setup and Ping Verification](wireless_topology.png)

### C. Windows Host Network Diagnostics (PowerShell / CMD)
**Use & Logic:** Inspects full NIC configuration (`ipconfig /all`), tests connectivity (`ping`), views ARP cache (`arp -a`), lists open ports (`netstat -an`), queries DNS (`nslookup`), and traces Layer 3 router hops (`tracert`).
```powershell
ipconfig /all
ping 192.168.1.1
arp -a
netstat -an
nslookup www.google.com
tracert www.google.com
```
