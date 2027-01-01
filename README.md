# Tree Museum

[![CI](https://github.com/roslindesiredziele-hash/Tree-Museum/actions/workflows/ci.yml/badge.svg)](https://github.com/roslindesiredziele-hash/Tree-Museum/actions/workflows/ci.yml)

A C++17 data-structures project comparing a binary search tree (BST), AVL tree, ternary search tree and std::set. Experiments examine insertion order, balancing, tree height, insertion/deletion and search costs.

## Data structures

- **BST:** iterative insertion, lookup, removal, height calculation, invariant validation, cloning and destruction. Explicit worklists avoid recursive call-stack growth on sorted or reverse-sorted adversarial input.
- **AVL:** self-balancing binary search tree with LL, RR, LR and RL rotations.
- **Ternary tree:** two-key nodes with left, middle and right search regions. Deletion is not implemented.
- **Balanced ternary construction:** uses a precomputed insertion order; it is not an online self-balancing tree.
- **std::set:** standard-library ordered-set baseline.

BST, AVL and TernaryTree own their nodes and implement the Rule of Five. AVL recursion remains bounded by its balance invariant; the unbalanced BST's operations and destruction use explicit worklists.

## Benchmark coverage

The benchmark compares insertion and resulting height; deletion for BST, AVL and std::set; and successful lookup for BST, AVL, ternary tree and std::set.

The fixed seed is 20261220. Input sizes are 127 through 16,383 keys. The output CSV includes OS, compiler/version, build label, available logical CPU thread count and seed. Thread count is not a CPU model; include the processor model in any manually published report. Current timings are arithmetic averages over 20 runs; they are machine-dependent and should not be interpreted as universal rankings.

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

The benchmark writes data/benchmark.csv. The graph script reads this file to generate figures in report/.

## Tests

Tests cover AVL rotations and invariants, copy/move ownership, tree lookup and structural validation. The BST suite also inserts 20,000 sorted and reverse-sorted keys, checks height and lookup, removes a subset and validates the remaining structure. These cases exercise the degenerate BST shape without relying on recursive operations.

## Complexity

| Structure | Search | Insert | Delete |
|---|---:|---:|---:|
| Unbalanced BST | O(h), O(n) worst | O(h), O(n) worst | O(h), O(n) worst |
| AVL | O(log n) | O(log n) | O(log n) |
| Ternary tree | O(h) | O(h) | Not implemented |
| std::set | O(log n) | O(log n) | O(log n) |

h is the current tree height. The balanced ternary insertion order has a different construction model and should not be interpreted as online balancing.

## Limitations

- Ternary-tree deletion is not implemented.
- Benchmark timings vary with hardware, compiler, optimization flags and system load.
- The current benchmark reports averages rather than median/IQR summaries; use the raw output with this limitation in mind.
- CPU thread count is an environment hint, not the exact CPU model.
