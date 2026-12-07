# Experiment 5: Error Detection using Cyclic Redundancy Check (CRC)

## Objective
Implement **CRC-16-CCITT** using Modulo-2 polynomial division (XOR) in C++ to append the Frame Check Sequence (FCS) at the sender and verify zero-syndrome integrity at the receiver.

## Theory
- **Generator Polynomial:** $G(x) = x^{16} + x^{12} + x^5 + 1$ (`10001000000100001`).
- **Encoding & Verification:** Append 16 zeros to the dataword, divide by $G(x)$ via Modulo-2 XOR to obtain the FCS remainder, transmit `data + FCS`, and verify zero remainder at the receiver.

## C++ Code
- [crc.cpp](crc.cpp)

### Run in VS Code Terminal
```powershell
g++ -std=c++11 crc.cpp -o crc.exe
.\crc.exe
```
