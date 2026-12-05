# Experiment 5: Error Detection using Cyclic Redundancy Check (CRC)

## Objective
Implement **Cyclic Redundancy Check (CRC-16-CCITT)** using Modulo-2 polynomial division (XOR) in C++ to generate the Frame Check Sequence (FCS) at the sender and verify zero-syndrome integrity at the receiver.

## Theory & Concepts
- **Generator Polynomial:** CRC-16-CCITT: $G(x) = x^{16} + x^{12} + x^5 + 1$ (`10001000000100001`).
- **Sender Encoding:** Append $r = 16$ zero bits to the dataword $D(x)$, divide by $G(x)$ via Modulo-2 XOR, and append the remainder $R(x)$ (FCS) to form codeword $C(x)$.
- **Receiver Check:** Divide received codeword by $G(x)$; a zero remainder indicates no detected transmission errors.

## C++ Code
- [cpp/crc.cpp](cpp/crc.cpp)

### Compile & Run
```powershell
g++ -std=c++11 cpp/crc.cpp -o crc.exe
.\crc.exe
```

### Sample Output
```text
ASCII Character: A (0x41)
8-bit Data: 01000001
Generator Polynomial: 10001000000100001 (CRC-16-CCITT)
Calculated Remainder (FCS): 1101011001001100
Transmitted Code Word: 010000011101011001001100
Syndrome Remainder Check: 0000000000000000
Verification: No error detected. Data accepted.
```
