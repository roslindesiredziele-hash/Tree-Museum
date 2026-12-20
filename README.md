# Tree Museum

Assignment III – Tree Museum

University of Lodz  
Algorithms and Data Structures

---

# Overview

Tree Museum is a C++ project that investigates the practical behavior of several tree-based data structures through empirical benchmarking.

The project implements and evaluates:

- Binary Search Tree (BST)
- AVL Tree
- Random Ternary Tree
- Balanced Ternary Tree
- C++ Standard Library `std::set`

The study focuses on:

- insertion performance,
- deletion performance,
- resulting tree height,
- influence of insertion order,
- balancing strategies,
- branching factor.

The benchmark framework generates datasets, executes repeated measurements, exports benchmark results to CSV format, and generates graphs used in the final analysis. Random insertion orders use the fixed seed `20261220`, which is written into every CSV row so a run can be reproduced.

---

# Assignment Tasks

## Task 1 – An Introduction to Applied Dendrology

Compare insertion performance and resulting heights of:

1. BST with random insertion order
2. BST with balanced insertion order
3. `std::set`

---

## Task 2 – Pruning the Bushes

Compare deletion performance of:

1. BST
2. `std::set`

---

## Task 3 – Grow Your Own Arboretum

Extend the project by implementing and evaluating:

1. AVL Tree
2. Random Ternary Tree
3. Balanced Ternary Tree

and compare them against the structures from Tasks 1 and 2.

---

# Project Structure

```text
Assignment-III_Tree_museum/
│
├── data/
│   └── benchmark.csv
│
├── report/
│   ├── graph.py
│   ├── insertion_time.png
│   ├── tree_height.png
│   ├── deletion_time.png
│   ├── avl_height_comparison.png
│   ├── avl_vs_bst_insert.png
│   ├── avl_vs_bst_delete.png
│   ├── ternary_height_comparison.png
│   └── ternary_insert_comparison.png
│
├── src/
│   ├── BST.h
│   ├── BST.cpp
│   ├── AVL.h
│   ├── AVL.cpp
│   ├── TernaryTree.h
│   ├── TernaryTree.cpp
│   ├── Benchmark.h
│   ├── Benchmark.cpp
│   └── main.cpp
│
├── Utils/
│   ├── Utils.h
│   └── Utils.cpp
│
├── task1_report.docx
├── task2_report.docx
├── README.md
└── .gitignore
```

---

# Requirements

## Compiler

The project requires a C++17-compatible compiler.

Tested with:

```text
g++ (MinGW-w64)
```

Examples:

- GCC 11+
- Clang 14+
- Visual Studio 2022

---

## Python

Python is required for graph generation.

Tested with:

```text
Python 3.13
```

Required packages:

```bash
pip install pandas matplotlib
```

---

## Operating System and Timing

The project uses the portable timing wrapper in `TimerCompat.h`, based on `std::chrono::steady_clock`. The current CMake build and GitHub Actions workflow validate the project on Linux; the C++17 code can also be built with a compatible local toolchain.

---

# Building

Configure and build with CMake (Release enables compiler optimizations):

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

---

# Running

Execute:

```bash
./build/tree_benchmark
```

The program:

1. Generates benchmark datasets.
2. Executes insertion benchmarks.
3. Executes deletion benchmarks.
4. Measures resulting tree heights.
5. Stores measurements in:

```text
data/benchmark.csv
```

---

# Generating Graphs

Generate all figures with:

```bash
python report/graph.py
```

Generated graphs:

```text
insertion_time.png
tree_height.png
deletion_time.png
avl_height_comparison.png
avl_vs_bst_insert.png
avl_vs_bst_delete.png
ternary_height_comparison.png
ternary_insert_comparison.png
```

---

# Implemented Data Structures

## Binary Search Tree

Node structure:

```cpp
struct Node
{
    int key;

    Node* left;
    Node* right;
};
```

Implemented operations:

```text
insert()
remove()
height()
size()
empty()
```

Duplicates are ignored. `validateInvariants()` checks strict BST ordering and confirms the stored node count.

---

## Ownership and the Rule of Five

BST, AVL, and TernaryTree own their nodes through raw pointers. Each class defines all five special member functions:

- Destructor: recursively releases owned nodes.
- Copy constructor: recursively clones the complete node structure, creating an independent tree.
- Copy assignment: uses copy-and-swap so the destination remains unchanged if allocation during copying fails.
- Move constructor: transfers the root pointer and node count, then leaves the source empty.
- Move assignment: releases the destination's current nodes, transfers ownership, and leaves the source empty.

The AVL clone preserves each node's cached height. The ternary-tree clone preserves both keys, the second-key flag, and all three child links. Moved-from objects remain valid and reusable.

## AVL Tree

Node structure:

```cpp
struct Node
{
    int key;

    int nodeHeight;

    Node* left;
    Node* right;
};
```

Implemented operations:

```text
insert()
remove()
contains()
height()
size()
empty()
```

Balancing uses:

```text
LL Rotation
RR Rotation
LR Rotation
RL Rotation
```

The AVL tree automatically restores balance after insertions and deletions. `validateInvariants()` recursively checks strict BST ordering, cached node heights, and the AVL balance-factor limit.

---

## Ternary Tree

Node structure:

```cpp
struct Node
{
    int leftKey;
    int rightKey;

    bool hasSecondKey;

    Node* left;
    Node* middle;
    Node* right;
};
```

Routing rules:

```text
key < leftKey
    -> left subtree

leftKey < key < rightKey
    -> middle subtree

key > rightKey
    -> right subtree
```

Implemented operations:

```text
insert()
contains()
height()
size()
empty()
```

Deletion is not implemented for the ternary tree and remains a documented limitation. `validateInvariants()` checks key ordering across all three child regions and verifies the stored key count.

---

## Balanced Ternary Tree

The balanced ternary tree uses a custom insertion order generated recursively. This construction requires the complete sorted key set to be known in advance; it is not an online self-balancing tree.

For each key range:

1. Divide the range into thirds.
2. Select two partition keys.
3. Insert both partition keys.
4. Recursively process:
   - left third,
   - middle third,
   - right third.

This produces substantially smaller heights than random ternary insertion.

---

# Complexity Analysis

| Structure | Search | Insert | Delete | Height |
|------------|---------|---------|---------|---------|
| BST (Random) | O(log n) avg, O(n) worst | O(log n) avg, O(n) worst | O(log n) avg, O(n) worst | O(n) worst |
| BST (Balanced Order) | O(log n) | O(log n) | O(log n) average | O(log n) |
| AVL Tree | O(log n) | O(log n) | O(log n) | O(log n) |
| std::set (Red–Black Tree) | O(log n) | O(log n) | O(log n) | O(log n) |
| Random Ternary Tree | O(h) avg, O(n) worst | O(h) avg, O(n) worst | Not Implemented | O(n) worst |
| Balanced Ternary Tree | O(log₃ n) | O(log₃ n) | Not Implemented | O(log₃ n) |

where:

```text
h = tree height
```

---

# Benchmark Methodology

## Dataset and insertion orders

Each run uses the integer keys `1, 2, ..., n` for:

```text
127, 255, 511, 1023, 2047, 4095, 8191, 16383
```

The balanced BST and balanced ternary experiments use deterministic insertion orders generated from the sorted key set. Randomized experiments use `std::shuffle` with `std::mt19937`.

The benchmark seed is `20261220`. For a given input size, the same shuffled key order is used by each structure that is intended to receive random insertion order. The seed is included in every CSV row. The same order is reused for the 20 timing repetitions; repetitions therefore measure timing variation, not variation between random input permutations.

## Measurements

- 20 repetitions per benchmark configuration.
- Arithmetic mean of the 20 measured durations.
- Timing uses `src/TimerCompat.h`, which wraps `std::chrono::steady_clock` using nanosecond ticks.
- Insertion and deletion are timed separately. Tree height is read after insertion.
- Tree construction and key generation occur outside the timed insertion/deletion interval.

The CSV file `data/benchmark.csv` is the source of truth for timing values. Absolute timings depend on the machine and runner load. Compare trends only when the compiler, build type, hardware and benchmark conditions are comparable.

## Reproducing the experiment

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/tree_benchmark
python -m pip install pandas matplotlib
python report/graph.py
```

Run the benchmark from the repository root. It overwrites `data/benchmark.csv`; the graph script reads that CSV and regenerates the eight PNG figures in `report/`.

---

# Recorded Structural Results

The current committed CSV records these average heights:

| Keys | Random BST | Balanced BST | AVL | Random ternary | Balanced ternary |
|------:|------------:|-------------:|----:|---------------:|-----------------:|
| 127 | 19 | 7 | 8 | 10 | 5 |
| 255 | 15 | 8 | 10 | 10 | 6 |
| 511 | 18 | 9 | 11 | 10 | 6 |
| 1023 | 22 | 10 | 12 | 13 | 7 |
| 2047 | 24 | 11 | 13 | 14 | 7 |
| 4095 | 28 | 12 | 14 | 17 | 8 |
| 8191 | 29 | 13 | 16 | 19 | 9 |
| 16383 | 31 | 14 | 17 | 18 | 9 |

These heights are structural measurements, not execution-time claims. In particular, the balanced ternary tree is constructed from a precomputed sorted key set; it is not an online self-balancing tree.

---

# Limitations and Interpretation

- Randomized input uses one deterministic permutation per size, shared by the compared random-insertion structures. Repeated timing runs do not generate new permutations.
- All datasets contain sequential integer keys. Other key distributions may produce different tree shapes.
- The balanced BST and balanced ternary structures use precomputed insertion orders. Their construction cost is not included in insertion timings.
- Ternary-tree deletion is not implemented. Deletion comparisons therefore cover BST, AVL and `std::set` only.
- Timing results are machine-dependent and should not be treated as universal rankings. Small differences may be measurement noise.
- `std::set` is a standard-library ordered associative container; its internal implementation is implementation-dependent.

---

# Conclusions

The experiment illustrates how insertion order, balancing and branching factor affect tree height and operation costs.

The random BST reaches height 33 at 16,383 keys, while the AVL tree reaches height 17 and the balanced BST height 14. The balanced ternary construction reaches height 9, but it relies on knowing the complete sorted key set in advance and should not be compared to an online self-balancing structure without that qualification.

Use the regenerated CSV and graphs for timing observations. Do not copy timing numbers from an older run into this README: the CSV is authoritative, and execution times vary by machine.

---

# Author

**Desire Roslin Dziele**

University of Łódź  
Algorithms and Data Structures
