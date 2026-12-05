# Experiment 4: Error Detection and Correction using Hamming Code

## Objective
Implement **Hamming Code (12, 8)** in C++ to encode 8-bit ASCII characters with 4 parity bits, inject a single-bit transmission error, compute the syndrome vector, and automatically correct the corrupted bit.

## Theory & Concepts
- **Redundancy Bound:** $2^r \ge m + r + 1$. For $m = 8$ data bits, $r = 4$ parity bits are required (total `12` bits).
- **Bit Placement:** Parity bits occupy power-of-2 positions (`1, 2, 4, 8`); data bits occupy positions `3, 5, 6, 7, 9, 10, 11, 12`.
- **Syndrome Decoding:** Recomputing parity checks produces syndrome $S = (s_8 s_4 s_2 s_1)_2$. If $S = 0$, no error occurred; if $S > 0$, the decimal value of $S$ pinpoints the exact corrupted bit position to flip.

## C++ Code
- [cpp/hamming.cpp](cpp/hamming.cpp)

### Compile & Run
```powershell
g++ -std=c++11 cpp/hamming.cpp -o hamming.exe
.\hamming.exe
```

### Sample Output
```text
ASCII Character: A (Binary: 01000001)
Encoded 12-bit Hamming Code: 100010010001
Received Code with Error injected at bit 5: 100000010001
Calculated Syndrome Error Position: Bit 5
Corrected Hamming Code: 100010010001
```
