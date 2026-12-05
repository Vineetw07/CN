# Experiment 3: Switch & Router Configuration and Port Assignment

## Objective
Configure a Cisco `2960-24TT` switch and a Cisco `1941` router in Cisco Packet Tracer, perform interface port assignment (access/VLAN and trunk modes), assign a Layer 3 default gateway IP, and verify LAN + gateway reachability.

## Theory & Concepts
- **VLAN (Virtual Local Area Network):** Logically segments a physical switch into isolated broadcast domains (`IEEE 802.1Q`).
- **Access Port:** Connects an end host (PC/printer) and carries untagged frames for a single assigned VLAN.
- **Trunk Port:** Connects switches or routers, tagging frames with a 4-byte `802.1Q` header to multiplex multiple VLANs across one cable.
- **Default Gateway:** The local router IP address (`192.168.1.254`) used by hosts to reach destinations outside their subnet.

## Files in This Experiment
- [cisco_configurations.md](cisco_configurations.md) — Step-by-step Cisco IOS walkthrough with logic explanations and embedded CLI screenshots.
- [connections_and_setup.md](connections_and_setup.md) — Required components, port-to-port wiring table, IP addressing table, and setup instructions.
- [switch_router_config.txt](switch_router_config.txt) — Clean, aligned, directly copy-pasteable IOS CLI blocks for `Switch0`, `Router1`, and `PC0`.
- [images/](images/) — Packet Tracer screenshots (`switch_router_topology.png`, `switch_cli.png`, `router_cli.png`, `ping_cli.png`).

## Verification Summary
```text
Switch0# show interfaces status
Port      Name               Status       Vlan       Duplex  Speed Type
Fa0/1                        connected    1          a-full  a-100 10/100BaseTX
Fa0/2                        connected    1          a-full  a-100 10/100BaseTX

Router1# show ip interface brief
Interface              IP-Address      OK? Method Status                Protocol
GigabitEthernet0/0     192.168.1.254   YES manual up                    up
```
