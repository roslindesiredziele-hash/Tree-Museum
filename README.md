# Tree Museum

[![CI](https://github.com/roslindesiredziele-hash/Tree-Museum/actions/workflows/ci.yml/badge.svg)](https://github.com/roslindesdesiredziele-hash/Tree-Museum/actions/workflows/ci.yml)

A C++17 data-structures project comparing a binary search tree (BST), AVL tree, ternary search tree and `std::set`. Experiments examine insertion order, balancing, tree height, insertion/deletion and successful-search costs.

## Data structures

- **BST:** iterative insertion, lookup, removal, height calculation, invariant validation, cloning and destruction. Explicit worklists avoid recursive call-stack growth on sorted or reverse-sorted adversarial input.
- **AVL:** self-balancing binary search tree with LL, RR, LR and RL rotations.
- **Ternary tree:** two-key nodes with left, middle and right search regions. Deletion is not implemented.
- **Balanced ternary construction:** uses a precomputed insertion order; it is not an online self-balancing tree.
- **`std::set`:** standard-library ordered-set baseline.

BST, AVL and TernaryTree own their nodes and implement the Rule of Five. AVL recursion remains bounded by its balance invariant; the unbalanced BST's operations and destruction use explicit worklists.

## Benchmark coverage and methodology

The benchmark reports insertion timings for random-order BST, balanced-order BST, AVL and `std::set`; deletion timings for BST, AVL and `std::set`; and successful lookup timings for BST, AVL, ternary tree and `std::set`. Tree height is included for the BST and AVL insertion rows where the implementation exposes it.

Each operation is measured 20 times per input size. The output reports the median, first quartile (Q1), third quartile (Q3) and interquartile range (IQR = Q3 - Q1), in milliseconds. Quartiles use linear interpolation between adjacent sorted samples. The starting operation is rotated between runs to reduce systematic timing bias.

The fixed seed is `20261220`. Input sizes are 127 through 16,383 keys. The CSV records OS, compiler/version, CMake build configuration, configured global and active-configuration C++ flags, CPU model, logical CPU thread count and seed. CPU-model detection uses platform-provided information and may return `unknown` where unavailable. Logical thread count is reported as an environment descriptor; the benchmark itself is single-threaded.

Timings are machine-dependent and should not be interpreted as universal rankings. Setup work for deletion and search is performed outside the timed section; successful-search measurements query every generated key.

## Build and test

Requirements: CMake 3.20+ and a C++17 compiler.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Run from the repository root:

```bash
./build/tree_benchmark
python -m pip install pandas matplotlib
python report/graph.py
```

The benchmark creates `data/` if needed and writes `data/benchmark.csv`. The graph script reads this file to generate figures in `report/`.

## Tests

Tests cover AVL rotations and invariants, copy/move ownership, tree lookup and structural validation. The BST suite also inserts 20,000 sorted and reverse-sorted keys, checks height and lookup, removes a subset and validates the remaining structure. These cases exercise the degenerate BST shape without relying on recursive operations.

## Complexity

| Structure | Search | Insert | Delete |
|---|---:|---:|---:|
| Unbalanced BST | O(h), O(n) worst | O(h), O(n) worst | O(h), O(n) worst |
| AVL | O(log n) | O(log n) | O(log n) |
| Ternary tree | O(h) | O(h) | Not implemented |
| `std::set` | O(log n) | O(log n) | O(log n) |

h is the current tree height. The balanced ternary insertion order has a different construction model and should not be interpreted as online balancing.

## Limitations

- Ternary-tree deletion is not implemented.
- Benchmark timings vary with hardware, compiler, optimization flags and system load.
- The CSV records configured C++ flags; toolchain-injected defaults and flags applied outside CMake may not be represented.
- CPU-model detection depends on platform facilities and may report `unknown`.
- The search benchmark measures successful lookups only.
