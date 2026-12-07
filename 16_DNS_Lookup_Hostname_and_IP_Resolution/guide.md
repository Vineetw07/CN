# Experiment 16: DNS Lookup Program — Hostname & IP Resolution

## Objective
Implement a DNS Lookup program in Java (`java.net.InetAddress`, following Assignment 16 of the course PDF) that accepts a URL/hostname or IP address and resolves both its IP address (`getHostAddress()`) and canonical hostname (`getCanonicalHostName()`).

## Java Code
- [DNSLookup.java](DNSLookup.java)

### Run in VS Code Terminal
```powershell
javac DNSLookup.java
java DNSLookup
```

### Sample Output
```text
Enter URL or IP address: www.google.com
IP Address: 142.251.156.119
Host Name / URL: 142.251.156.119

Enter URL or IP address: 8.8.8.8
IP Address: 8.8.8.8
Host Name / URL: dns.google
```
