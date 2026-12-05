# Experiment 2: Cisco Packet Tracer Topologies & CLI Configurations

> For full hardware list, cabling pinouts, and IP addressing tables, see [connections_and_setup.md](connections_and_setup.md).

---

## 1. Wired Network Setup & Ping Verification

### Use & Logic
- **Purpose:** Verify Layer 2 switching (`2960-24TT`) and Layer 3 IPv4 connectivity between two directly switched workstations (`PC0` and `PC1`).
- **Logic:** When `PC0` (`192.168.1.1`) executes `ping 192.168.1.2`, it first broadcasts an ARP Request to discover `PC1`'s MAC address. `Switch0` records `PC0`'s MAC on `Fa0/1`, floods the ARP broadcast, learns `PC1`'s MAC on `Fa0/2` from the ARP Reply, and thereafter switches all ICMP Echo Request/Reply frames directly between `Fa0/1` and `Fa0/2`.

### Copy-Paste CLI Commands (Run on `PC0` Command Prompt)
```text
ipconfig
ping 192.168.1.2
arp -a
```

### Packet Tracer Verification
![Cisco Packet Tracer Wired Network Setup](images/wired_topology.png)

---

## 2. Wireless Network Setup & Ping Verification

### Use & Logic
- **Purpose:** Verify IEEE 802.11 wireless association and frame bridging via `AccessPoint-PT` between `Tablet PC0` (`192.168.2.1`) and `Tablet PC1` (`192.168.2.2`).
- **Logic:** `Access Point0` acts as a Layer 2 wireless bridge. Once both tablets associate with the same SSID (`Default`) and hold IPs in the `192.168.2.0/24` subnet, ICMP Echo packets traverse the wireless medium via the Access Point with slightly higher RTT (10–30 ms in simulation) than wired Ethernet (<1 ms).

### Copy-Paste CLI Commands (Run on `Tablet PC0` Command Prompt)
```text
ipconfig
ping 192.168.2.2
arp -a
```

### Packet Tracer Verification
![Cisco Packet Tracer Wireless Network Setup](images/wireless_topology.png)

---

## 3. Windows Host Diagnostics Commands

### Use & Logic
- `ipconfig /all` inspects full adapter configuration (IPv4, Subnet Mask, Default Gateway, MAC address, DNS/DHCP servers).
- `ping` checks end-to-end ICMP reachability and round-trip latency.
- `arp -a` inspects the local IPv4-to-MAC Address Resolution Protocol cache.
- `netstat -an` lists all active TCP connections and listening TCP/UDP ports.
- `nslookup` queries configured DNS servers for A/AAAA/PTR records.
- `tracert` discovers intermediate Layer 3 router hops by incrementing IP TTL values.

### Copy-Paste PowerShell / CMD Script
```powershell
ipconfig /all
ping 192.168.1.1
arp -a
netstat -an
nslookup www.google.com
tracert www.google.com
```

---

## 4. Connections & Required Components Summary

- **Wired Topology:** `Switch0 (2960-24TT)` connected to `PC0` (`Fa0/1`) and `PC1` (`Fa0/2`) via Copper Straight-Through cables.
- **Wireless Topology:** `Access Point0 (AccessPoint-PT)` associated wirelessly with `Tablet PC0` (`192.168.2.1/24`) and `Tablet PC1` (`192.168.2.2/24`).
- Full setup steps and cabling tables are documented in [connections_and_setup.md](connections_and_setup.md).
