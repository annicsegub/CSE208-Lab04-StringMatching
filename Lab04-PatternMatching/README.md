# Lab 04: DNA Pattern Matching using KMP (Linear and Circular)

**University:** Green University of Bangladesh
**Course:** CSE 208 (Algorithms Lab) | **Section:** 250-D2
**Name:** Most: Anni Akther | **ID:** 223002124

## Problem
Given a DNA sequence (characters A, C, G, T) and a pattern, find all starting indices (0-based,
overlapping matches included) of the pattern in the sequence, both as a **linear** sequence and
as a **circular** sequence (the last character is connected to the first). If there is no match,
print `Not Found`.

## Approach
- **KMP (linear):** build the LPS (longest proper prefix which is also a suffix) table of the pattern,
  then scan the sequence once. On a mismatch, the pattern index falls back using the LPS table,
  so the text index never moves backward.
- **Circular matching:** append the first `m - 1` characters of the sequence to its end and run the
  same KMP search. Every match that wraps around the end becomes a normal match, and the starting
  indices are exactly `0 .. n-1`.
- **Rabin-Karp** (not implemented) is compared with KMP in the report: it uses a rolling hash to compare
  the pattern with each window of the text.

## Complexity
| Part | Time | Space |
|---|---|---|
| LPS table | O(m) | O(m) |
| Linear KMP search | O(n + m) | O(m) |
| Circular KMP search | O(n + m) | O(n + m) for the extended text |

## Files
| File | Description |
|---|---|
| `kmp.c` | Source code |
| `input1.txt` | Sample input 1 |
| `input2.txt` | Sample input 2 |

## How to Compile and Run
```
gcc kmp.c -o kmp
./kmp input1.txt          # Windows: kmp.exe input1.txt
./kmp input2.txt
```
If no file is given, the program tries `input.txt`, and if that is missing it reads from standard input.

## Sample Input and Output
| Input | Output |
|---|---|
| `ATATAT` / `ATA` | `Linear Matching: 0 2` / `Circular Matching: 0 2 4` |
| `ACGT` / `TAC` | `Linear Matching: Not Found` / `Circular Matching: 3` |
