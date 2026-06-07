[README.md](https://github.com/user-attachments/files/28689562/README.md)
# Running Median from a Stream

A from-scratch C++17 implementation of the two-heap algorithm for maintaining
the running median of an unbounded stream of numbers.

---

## Reading the report and README

Open `report\report.md and README\README.md` in any text editor (Notepad works). For properly
rendered tables and formatting, drag the file into VS Code and press
Ctrl+Shift+V.

---

## Requirements

- Windows 10/11 with PowerShell
- g++ 7 or higher (you have 14.2 via MSYS2 — you're good)

---

## File layout

```
running_median/
├── include/
│   └── running_median.h          # MinHeap, MaxHeap, RunningMedian<T>
├── src/
│   └── demo.cpp                  # demo application
├── tests/
│   └── test_running_median.cpp   # 29 tests + benchmark
├── report/
│   └── report.md                 # technical report
├── Makefile
└── README.md                     # this file
```

---

## How to build (Windows / PowerShell)

Open PowerShell, navigate to the folder, then run the two compile commands:

```powershell
cd C:\Users\YourUserName\Downloads\running_median

g++ -std=c++17 -O2 -Iinclude -o running_median_demo src\demo.cpp
g++ -std=c++17 -O2 -Iinclude -o test_running_median tests\test_running_median.cpp
```

This produces two .exe files in the same folder.

---

## How to run

### Demo
```powershell
.\running_median_demo
```
Shows two built-in demos: a small hand-traceable sequence and a simulated
stock price stream of 50 ticks. You can also use:

```powershell
# Feed in your own integers one at a time
.\running_median_demo interactive

# Random stream of N integers
.\running_median_demo random 100000
```

### Tests
```powershell
.\test_running_median
```
Runs 29 tests covering normal cases, edge cases, and stress tests, then prints
a timing benchmark across four input sizes (10k, 100k, 1M, 5M insertions).
Expected output ends with:
```
Results: 29 / 29 tests passed
```

---

## Algorithm in one paragraph

Two heaps partition the stream at all times. A max-heap (`lower_`) holds the
smaller half of all values seen so far; a min-heap (`upper_`) holds the larger
half. After every insertion a rebalance step ensures the two heaps never differ
in size by more than one. This makes the median always readable in O(1) — it is
either the root of `lower_` (odd count) or the average of both roots (even
count). Insertion costs O(log n) and space is O(n).




