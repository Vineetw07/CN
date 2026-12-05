# Experiment 9: Cisco Packet Tracer OSPFv2 Configurations & Walkthrough

> For complete hardware inventory, cabling pinouts, Sniffer placement, and IP addressing tables, see [connections_and_setup.md](connections_and_setup.md).

---

## Topologies

![OSPFv2 3-Router Triangle Topology](images/ospf_triangle_topology.png)

![OSPFv2 Topology with In-Line Packet Sniffer](images/ospf_sniffer_topology.png)

---

## 1. Router `R1` Configuration (Router ID `1.1.1.1`)

### Use & Logic
- **Purpose:** Configure `R1`'s LAN gateway (`192.168.1.1/24`), point-to-point WAN links toward `R2` (`10.0.12.1/30`) and `R3` (`10.0.13.1/30`), and advertise all three subnets into **OSPF Area 0**.
- **Logic:** OSPF uses **wildcard masks** (`255.255.255.255 - Subnet Mask`) in `network` statements (`0.0.0.3` matches a `/30` point-to-point link). Setting `router-id 1.1.1.1` ensures deterministic neighbor identification in `show ip ospf neighbor`.

### Copy-Paste IOS Configuration (`R1`)
```cisco
enable
configure terminal
hostname R1
interface FastEthernet0/0
 ip address 192.168.1.1 255.255.255.0
 no shutdown
 exit
interface Serial0/0/0
 ip address 10.0.12.1 255.255.255.252
 clock rate 64000
 no shutdown
 exit
interface Serial0/0/1
 ip address 10.0.13.1 255.255.255.252
 clock rate 64000
 no shutdown
 exit
router ospf 1
 router-id 1.1.1.1
 network 192.168.1.0 0.0.0.255 area 0
 network 10.0.12.0 0.0.0.3 area 0
 network 10.0.13.0 0.0.0.3 area 0
 exit
end
write memory
```

---

## 2. Router `R2` Configuration (Router ID `2.2.2.2`)

### Use & Logic
- **Purpose:** Connect `R2` to `R1` (`10.0.12.2/30`) and `R3` (`10.0.23.1/30`), advertise LAN `192.168.2.0/24`, and form the upper redundant vertex of the OSPF triangle.

### Copy-Paste IOS Configuration (`R2`)
```cisco
enable
configure terminal
hostname R2
interface FastEthernet0/0
 ip address 192.168.2.1 255.255.255.0
 no shutdown
 exit
interface Serial0/0/0
 ip address 10.0.12.2 255.255.255.252
 no shutdown
 exit
interface Serial0/0/1
 ip address 10.0.23.1 255.255.255.252
 clock rate 64000
 no shutdown
 exit
router ospf 1
 router-id 2.2.2.2
 network 192.168.2.0 0.0.0.255 area 0
 network 10.0.12.0 0.0.0.3 area 0
 network 10.0.23.0 0.0.0.3 area 0
 exit
end
write memory
```

---

## 3. Router `R3` Configuration (Router ID `3.3.3.3`)

### Use & Logic
- **Purpose:** Terminate the links from `R1` (`10.0.13.2/30`) and `R2` (`10.0.23.2/30`), advertise LAN `192.168.3.0/24`, and compute SPF shortest-cost paths across Area 0.

### Copy-Paste IOS Configuration (`R3`)
```cisco
enable
configure terminal
hostname R3
interface FastEthernet0/0
 ip address 192.168.3.1 255.255.255.0
 no shutdown
 exit
interface Serial0/0/0
 ip address 10.0.13.2 255.255.255.252
 no shutdown
 exit
interface Serial0/0/1
 ip address 10.0.23.2 255.255.255.252
 no shutdown
 exit
router ospf 1
 router-id 3.3.3.3
 network 192.168.3.0 0.0.0.255 area 0
 network 10.0.13.0 0.0.0.3 area 0
 network 10.0.23.0 0.0.0.3 area 0
 exit
end
write memory
```

---

## 4. Verification Commands

```cisco
show ip ospf neighbor
show ip route ospf
show ip ospf database
ping 192.168.2.1
```

---

## 5. Connections & Required Components Summary

- **Devices:** `3x Cisco 2911/2811 Routers` (`R1`, `R2`, `R3`), `2x PC-PT` (`PC1`, `PC2`), optional `Sniffer0` on `R1–R3`.
- **Packet Tracer File:** [packet_tracer/ass9_ospf.pkt](packet_tracer/ass9_ospf.pkt).
- Detailed port wiring and IP tables are in [connections_and_setup.md](connections_and_setup.md).
