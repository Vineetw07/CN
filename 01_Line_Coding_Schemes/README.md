# Experiment 1: Line Coding Schemes

## Objective
Implement a C++ program to encode a binary bit stream into digital electrical waveform representations across six standard line coding schemes and visualize them as ASCII waveforms.

## Theory & Concepts
1. **Unipolar NRZ:** Binary `1` $\rightarrow$ `+V`, Binary `0` $\rightarrow$ `0V`.
2. **Polar NRZ-L (Level):** Binary `0` $\rightarrow$ `+V`, Binary `1` $\rightarrow$ `-V`.
3. **Polar NRZ-I (Invert):** Binary `1` inverts the current signal level at the start of the bit interval; Binary `0` maintains the previous level.
4. **Bipolar AMI (Alternate Mark Inversion):** Binary `0` $\rightarrow$ `0V`; Binary `1` alternates between `+V` and `-V` (eliminates DC component).
5. **Manchester Encoding:** Mid-bit transition in every bit (`+V -> -V` for `1`, `-V -> +V` for `0`).
6. **Differential Manchester:** Always transitions at mid-bit; Binary `0` has an additional transition at the start of the bit period, while Binary `1` does not.

## C++ Code
- [cpp/line_coding.cpp](cpp/line_coding.cpp)

### Compile & Run
```powershell
g++ -std=c++11 cpp/line_coding.cpp -o line_coding.exe
.\line_coding.exe
```

### Sample Output
```text
Input Bits: 1 0 1 1 0 0 1

Unipolar NRZ:
+V | ----      ---- ----           ----
 0 |      ----           ---- ----

Polar NRZ-L:
+V |      ----           ---- ----
-V | ----      ---- ----           ----
```
