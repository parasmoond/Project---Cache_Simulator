# Multi-Level Cache Simulator using Intel PIN

This project was developed as part of the CS204 Computer Architecture course project.

The project uses Intel PIN for dynamic binary instrumentation to generate memory access traces from real program execution. These traces are then analyzed using a custom cache simulator supporting multiple cache configurations and replacement policies.

## Features

* Intel PIN based memory trace generation
* L1 and L2 cache simulation
* Set associative cache support
* LRU replacement policy
* FIFO replacement policy
* Cache hit/miss analysis
* Experimental evaluation using different cache sizes and associativity
* Graph based performance analysis

---

## Project Structure

```bash
.
├── mytrace.cpp
├── sim.cpp
├── trace.txt
├── graphs/
├── screenshots/
└── sample_outputs/
```

---

## How It Works

### 1. Memory Trace Generation

The `mytrace.cpp` PIN tool instruments the target program dynamically and records memory accesses during execution.

Example:

```bash
pin -t obj-intel64/mytrace.so -- /bin/ls
```

This generates a memory trace file:

```text
trace.txt
```

containing:

* memory reads
* memory writes
* instruction addresses
* accessed memory addresses

---

### 2. Cache Simulation

The generated trace file is processed using `sim.cpp`.

The simulator supports:

* configurable cache size
* configurable block size
* configurable associativity
* L1 and L2 cache hierarchy
* LRU and FIFO replacement policies

Example:

```bash
g++ sim.cpp -o sim
./sim
```

---

## Experimental Results

The simulator was tested using different:

* cache sizes
* associativity values
* replacement policies

The observations show:

* larger cache sizes improve hit rate
* higher associativity reduces conflict misses
* LRU generally performs better than FIFO

---

## Technologies Used

* C++
* Intel PIN
* STL Data Structures
* WSL (Windows Subsystem for Linux)

---

## Future Improvements

* GUI based visualization dashboard
* Additional replacement policies
* Automatic graph generation
* Performance comparison with optimal replacement policies

---

## Author
Paras Moond

