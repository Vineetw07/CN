# Experiment 2: Connections, Required Components & Setup Guide

## 1. Required Components (Cisco Packet Tracer)

### Topology A: Wired Local Area Network
| Component | Packet Tracer Model | Quantity | Purpose |
| :--- | :--- | :---: | :--- |
| **Layer 2 Switch** | `2960-24TT` (`Switch0`) | 1 | Forwards Ethernet frames selectively using its MAC (CAM) table |
| **End Host (PC)** | `PC-PT` (`PC0`, `PC1`) | 2 | Source and destination workstations for ICMP ping verification |
| **Ethernet Cable** | Copper Straight-Through | 2 | Connects unlike devices (`PC` FastEthernet $\leftrightarrow$ `Switch` FastEthernet) |

### Topology B: Wireless Local Area Network
| Component | Packet Tracer Model | Quantity | Purpose |
| :--- | :--- | :---: | :--- |
| **Wireless Access Point** | `AccessPoint-PT` (`Access Point0`) | 1 | Bridges IEEE 802.11 wireless frames across connected wireless clients |
| **Wireless End Host** | `TabletPC-PT` (`Tablet PC0`, `Tablet PC1`) | 2 | Wireless client devices communicating over Wi-Fi |

### Host Machine Software (OS Diagnostics)
- Windows PowerShell / Command Prompt (`ipconfig`, `ping`, `arp`, `netstat`, `tracert`, `nslookup`)
- Optional: `nmap` for local subnet host discovery (`nmap -sn 192.168.1.0/24`)

---

## 2. Port-to-Port Connections Table

### Topology A (Wired Network)
| Source Device | Source Port | Cable Type | Destination Device | Destination Port |
| :--- | :--- | :--- | :--- | :--- |
| `PC0` | `FastEthernet0` | Copper Straight-Through | `Switch0` | `FastEthernet0/1` |
| `PC1` | `FastEthernet0` | Copper Straight-Through | `Switch0` | `FastEthernet0/2` |

### Topology B (Wireless Network)
| Wireless Client | Interface | Connection Medium | Access Point | SSID |
| :--- | :--- | :--- | :--- | :--- |
| `Tablet PC0` | `Wireless0` | IEEE 802.11 Wireless | `Access Point0` | `Default` |
| `Tablet PC1` | `Wireless0` | IEEE 802.11 Wireless | `Access Point0` | `Default` |

---

## 3. IP Addressing Table

| Topology | Device | Interface | IPv4 Address | Subnet Mask | Default Gateway |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Wired** | `PC0` | `FastEthernet0` | `192.168.1.1` | `255.255.255.0` | Not required (same LAN) |
| **Wired** | `PC1` | `FastEthernet0` | `192.168.1.2` | `255.255.255.0` | Not required (same LAN) |
| **Wireless** | `Tablet PC0` | `Wireless0` | `192.168.2.1` | `255.255.255.0` | Not required (same WLAN) |
| **Wireless** | `Tablet PC1` | `Wireless0` | `192.168.2.2` | `255.255.255.0` | Not required (same WLAN) |

---

## 4. Step-by-Step Setup Instructions

1. **Build the Wired Topology:**
   - Place one `2960-24TT` switch (`Switch0`) and two `PC-PT` devices (`PC0`, `PC1`) on the Packet Tracer workspace.
   - Connect `PC0` (`FastEthernet0`) to `Switch0` (`FastEthernet0/1`) and `PC1` (`FastEthernet0`) to `Switch0` (`FastEthernet0/2`) using **Copper Straight-Through** cables. Wait until link triangles turn green.
   - Open `PC0` $\rightarrow$ **Desktop** $\rightarrow$ **IP Configuration**, select **Static**, and set IP `192.168.1.1`, Subnet Mask `255.255.255.0`. Repeat on `PC1` with IP `192.168.1.2`.
   - Open `PC0` $\rightarrow$ **Desktop** $\rightarrow$ **Command Prompt** and run `ping 192.168.1.2`.

2. **Build the Wireless Topology:**
   - Place one `AccessPoint-PT` (`Access Point0`) and two `TabletPC-PT` devices (`Tablet PC0`, `Tablet PC1`).
   - Confirm wireless association waves appear automatically between both tablets and `Access Point0` (both default to SSID `Default`).
   - Open `Tablet PC0` $\rightarrow$ **Desktop** $\rightarrow$ **IP Configuration**, select **Static**, and set IP `192.168.2.1`, Subnet Mask `255.255.255.0`. Repeat on `Tablet PC1` with IP `192.168.2.2`.
   - Open `Tablet PC0` $\rightarrow$ **Desktop** $\rightarrow$ **Command Prompt** and run `ping 192.168.2.2`.
