# Assignment 6 – Exploring Thread-Level Parallelism (TLP)

This project demonstrates **Thread-Level Parallelism (TLP)** using a simple multi-threaded DAXPY implementation written in C++.  
Originally designed to run under **gem5**, this version executes natively on macOS due to architecture limitations.  
It still achieves the same learning objectives — showing how multiple threads share work and improve performance on modern multi-core processors.

---

## Project Structure

```
├── simple_mt.cpp        # C++ source file (multi-threaded DAXPY)
├── simple_mt            # Compiled binary (after running g++)
├── screenshots/         # Output screenshots for 1, 2, and 4 threads
│   ├── run_1_thread.pnggit a
│   ├── run_2_threads.png
│   └── run_4_threads.png
├── Readme.md            # (this file)
└── Assignment6_Report.docx  # Final APA-formatted report

````

---

## Requirements

- macOS or Linux system  
- `g++` compiler (supporting C++17)  
- At least 4 CPU cores recommended for testing scaling  

---

## About the Experiment

The program performs a **DAXPY** (Double-Precision A·X Plus Y) operation:

\[
y[i] = a \times x[i] + y[i]
\]

The workload is divided evenly among user-specified threads.  
Each thread processes its own portion of the arrays, eliminating race conditions.

---

## How to Build and Run

### 1. Compile
```bash
g++ -O3 -std=c++17 -pthread simple_mt.cpp -o simple_mt
````

### 2. Run with Different Thread Counts

```bash
# Single-thread (baseline)
./simple_mt --threads 1 --n 20000000

# Two threads
./simple_mt --threads 2 --n 20000000

# Four threads
./simple_mt --threads 4 --n 20000000
```

---

## Example Output

```
DAXPY completed with 1 thread(s) in 29 ms.
y[0] = 5

DAXPY completed with 2 thread(s) in 22 ms.
y[0] = 5

DAXPY completed with 4 thread(s) in 32 ms.
y[0] = 5
```

* **1 → 2 threads:** ~1.3× speedup
* **4 threads:** Slight slowdown due to overhead and limited physical cores

These results confirm that **TLP improves performance** until synchronization and resource contention outweigh gains.

---

## Key Learning Points

* Demonstrates *shared-memory parallelism* using C++ threads.
* Shows the impact of increasing thread count on runtime performance.
* Reinforces Amdahl’s Law: scaling benefits taper as overhead grows.
* Replaces gem5 simulation with native execution due to platform constraints, while maintaining conceptual fidelity.


