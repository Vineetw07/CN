# Experiment 4: Error Detection and Correction using Hamming Code

## Objective
Implement **Hamming Code (12, 8)** in C++ to encode 8-bit ASCII characters with 4 parity bits, inject a single-bit error, compute the syndrome vector, and correct the corrupted bit.

## Theory
- **Redundancy Bound:** $2^r \ge m + r + 1$. For $m = 8$ data bits, $r = 4$ parity bits are required (12-bit codeword).
- **Placement:** Parity bits sit at power-of-2 positions (`1, 2, 4, 8`); data bits occupy positions `3, 5, 6, 7, 9, 10, 11, 12`.
- **Syndrome Decoding:** If $S = (s_8 s_4 s_2 s_1)_2 > 0$, its decimal value identifies the exact corrupted bit position to flip.

## C++ Code
- [hamming.cpp](hamming.cpp)

### Run in VS Code Terminal
```powershell
g++ -std=c++11 hamming.cpp -o hamming.exe
.\hamming.exe
```
