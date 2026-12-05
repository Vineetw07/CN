# Experiment 16: DNS Lookup Program — Hostname & IP Resolution

## Objective
Implement a C++ Winsock2 DNS resolver supporting **Forward Lookup** (Hostname $\rightarrow$ IPv4/IPv6 addresses via `getaddrinfo`) and **Reverse Lookup** (IP Address $\rightarrow$ Canonical Hostname via `getnameinfo`).

## Theory & Concepts
- **Forward Resolution (`getaddrinfo`):** Queries system/DNS resolvers and returns a linked list of `addrinfo` structures containing `AF_INET` (IPv4) and `AF_INET6` (IPv6) records.
- **Reverse Resolution (`getnameinfo`):** Queries DNS `PTR` records using `NI_NAMEREQD` to map a binary `sockaddr_in` IPv4 address back to its hostname.

## C++ Code
- [cpp/dns_lookup.cpp](cpp/dns_lookup.cpp)

### Compile & Run
```powershell
g++ -std=c++11 cpp/dns_lookup.cpp -o dns_lookup.exe -lws2_32
.\dns_lookup.exe
```

### Sample Output
```text
Enter choice: 1
Enter Hostname/URL: www.google.com
IP Addresses for www.google.com:
IPv4: 142.251.154.119
IPv6: 2001:4860:4826:7700::

Enter choice: 2
Enter IP Address: 8.8.8.8
Hostname: dns.google
```
