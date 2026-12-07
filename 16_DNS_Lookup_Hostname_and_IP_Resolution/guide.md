# Experiment 16: DNS Lookup Program — Hostname & IP Resolution

## Objective
Implement a menu-driven DNS Lookup program in Java (`java.net.InetAddress`, following Assignment 16 of the course PDF) that resolves hostnames/URLs to all `IPv4` and `IPv6` addresses and performs reverse lookup from an IP address to its hostname.

## Java Code
- [DNSLookup.java](DNSLookup.java) — Provides a loop menu with:
  1. **Hostname to IP:** Strips `http://`, `https://`, trailing `/path`, and optional `:port`, then prints all resolved `IPv4` (`Inet4Address`) and `IPv6` (`Inet6Address`) addresses using `InetAddress.getAllByName()`.
  2. **IP to Hostname:** Validates IP syntax, looks up the hostname via `getCanonicalHostName()`, and reports if no reverse DNS (PTR) record is found.
  3. **Exit**

### Run in VS Code Terminal
```powershell
javac DNSLookup.java
java DNSLookup
```

### Sample Output
```text
1. Hostname to IP
2. IP to Hostname
3. Exit
Enter choice: 1
Enter Hostname/URL: https://www.google.com:443/search
IP Addresses for www.google.com:
IPv4: 142.250.193.100
IPv6: 2404:6800:4009:82b:0:0:0:2004
1. Hostname to IP
2. IP to Hostname
3. Exit
Enter choice: 2
Enter IP Address: 8.8.8.8
Hostname: dns.google
1. Hostname to IP
2. IP to Hostname
3. Exit
Enter choice: 3
```
