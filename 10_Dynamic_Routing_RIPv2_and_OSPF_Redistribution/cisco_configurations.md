# Experiment 10: RIPv2 & OSPF–RIP Mutual Redistribution Configurations

> For full device inventory, port wiring, and subnet tables, see [connections_and_setup.md](connections_and_setup.md).

---

## 1. RIPv2 Multi-Router Ring Topology & Verification

![Cisco Packet Tracer 6-Router RIPv2 Topology](images/rip_topology.png)

### Use & Logic (`Router2` in Ring Topology)
- `version 2` enables classless VLSM subnet masks and multicast updates (`224.0.0.9`).
- `no auto-summary` disables automatic classful summarization on `10.0.0.0` WAN links.
- `passive-interface GigabitEthernet0/0` suppresses RIP advertisements toward end-user LAN switches while still advertising `192.168.30.0/24`.

### Copy-Paste IOS Configuration (`Router2`)
```cisco
enable
configure terminal
hostname Router2
interface GigabitEthernet0/0
 ip address 192.168.30.1 255.255.255.0
 no shutdown
 exit
interface GigabitEthernet0/1
 ip address 10.0.23.2 255.255.255.252
 no shutdown
 exit
interface GigabitEthernet0/2
 ip address 10.0.34.1 255.255.255.252
 no shutdown
 exit
router rip
 version 2
 no auto-summary
 passive-interface GigabitEthernet0/0
 network 10.0.0.0
 network 192.168.30.0
 exit
end
write memory
```

### Verification Screenshots
![Router2 RIP Routing Table and Protocol Output](images/rip_cli.png)
![Router2 RIP Database Output](images/rip_database_cli.png)
![Packet Tracer RIP & ICMP Simulation Mode](images/rip_simulation.png)

---

## 2. Coexistence of OSPF and RIP: Mutual Route Redistribution (ASBR)

### Conceptual Logic
- **Can OSPF and RIP work on the same network?** **Yes.** An **Autonomous System Boundary Router (ASBR)** connects both domains and translates routes in both directions:
  - **Administrative Distance (AD):** OSPF = `110`, RIP = `120` (OSPF routes are preferred).
  - **Seed Metrics:** OSPF link costs (e.g., `20`, `64`) exceed RIP's `15`-hop limit, so injecting OSPF into RIP **requires** an explicit hop-count seed metric (`metric 2`). Injecting RIP into OSPF uses `metric 20 subnets` (`O E2` external routes).

### Copy-Paste IOS Configuration (`R2` — ASBR)
```cisco
enable
configure terminal
hostname R2
interface Serial0/0/0
 ip address 10.1.1.2 255.255.255.252
 no shutdown
 exit
interface Serial0/0/1
 ip address 10.2.2.1 255.255.255.252
 clock rate 64000
 no shutdown
 exit
router ospf 1
 router-id 2.2.2.2
 network 10.1.1.0 0.0.0.3 area 0
 redistribute rip metric 20 subnets
 exit
router rip
 version 2
 no auto-summary
 network 10.0.0.0
 redistribute ospf 1 metric 2
 exit
end
write memory
```

> Complete configurations for `R1`, `R2`, and `R3` are available in [rip_configuration.txt](rip_configuration.txt) and [ospf_rip_redistribution.txt](ospf_rip_redistribution.txt).

---

## 3. Connections & Required Components Summary

- **6-Router RIPv2 Ring:** `6x 2911` routers, `6x 2960-24TT` switches, `24x PC-PT` hosts.
- **3-Router ASBR Redistribution:** `R1` (OSPF Area 0), `R2` (ASBR running OSPF + RIPv2), `R3` (RIPv2).
- Detailed port wiring and setup steps are in [connections_and_setup.md](connections_and_setup.md).
