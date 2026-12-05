# Experiment 2: Small Computer Network Setup & Networking Diagnostics

## Objective
Design and test small wired and wireless local area networks in Cisco Packet Tracer, and execute standard operating system network diagnostic utilities (`ipconfig`, `ping`, `arp`, `netstat`, `nslookup`, `tracert`).

## Theory & Concepts
- **Hub (Layer 1):** Multiport physical repeater that floods incoming electrical signals to all other ports.
- **Switch (Layer 2):** Maintains a CAM (MAC Address) table and forwards Ethernet frames selectively to the destination port.
- **Access Point (AP):** Bridges wireless IEEE 802.11 frames to wired IEEE 802.3 Ethernet frames.
- **Cabling Pinouts:** Straight-Through cables (`T568A–T568A` or `T568B–T568B`) connect unlike devices (`PC` to `Switch`); Crossover cables connect like devices (`PC` to `PC`, `Switch` to `Switch`, `Router` to `Router`).

## Files in This Experiment
- [cisco_configurations.md](cisco_configurations.md) — Topology walkthrough, CLI logic, copy-paste commands, and Packet Tracer screenshots.
- [connections_and_setup.md](connections_and_setup.md) — Required components, port-to-port wiring table, IP addressing table, and step-by-step setup.
- [diagnostics_commands.txt](diagnostics_commands.txt) — Ready-to-copy CLI commands for Packet Tracer and Windows PowerShell.
- [images/wired_topology.png](images/wired_topology.png) — Wired Switch0 + PC0/PC1 ping verification screenshot.
- [images/wireless_topology.png](images/wireless_topology.png) — Wireless Access Point0 + Tablet PC ping verification screenshot.

## Expected Output Verification
```text
C:\> ping 192.168.1.2
Pinging 192.168.1.2 with 32 bytes of data:
Reply from 192.168.1.2: bytes=32 time<1ms TTL=128
Reply from 192.168.1.2: bytes=32 time<1ms TTL=128
Reply from 192.168.1.2: bytes=32 time<1ms TTL=128
Reply from 192.168.1.2: bytes=32 time<1ms TTL=128

Ping statistics for 192.168.1.2:
    Packets: Sent = 4, Received = 4, Lost = 0 (0% loss)
```
