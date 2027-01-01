# Advanced Data Structures and Algorithms Practice

Practice programs for **Advanced Data Structures and Algorithms** (B.Tech CSE curriculum), implemented in **C**.

**Author:** Nikhil Malakala, CSE, Aditya University

## Practice Questions

| Unit | Question | Program |
|------|----------|---------|
| I | Implement collision resolution techniques of Hash data structure | [01-hash-collision-resolution.c](unit-1/01-hash-collision-resolution.c) |
| II | Implement AVL tree operations | [01-avl-tree-operations.c](unit-2/01-avl-tree-operations.c) |
| II | Implement Max heap and Min heap operations | [02-max-heap-min-heap.c](unit-2/02-max-heap-min-heap.c) |
| III | Sort the given list of elements using Merge sort technique using divide and conquer approach | [01-merge-sort.c](unit-3/01-merge-sort.c) |
| III | Implement Single Source Shortest Paths using greedy approach | [02-dijkstra-single-source-shortest-path.c](unit-3/02-dijkstra-single-source-shortest-path.c) |
| IV | Implement 0/1 Knapsack problem using Dynamic Programming approach | [01-knapsack-01-dynamic-programming.c](unit-4/01-knapsack-01-dynamic-programming.c) |
| IV | Implement all pairs shortest path problem using Dynamic Programming approach | [02-floyd-warshall-all-pairs-shortest-path.c](unit-4/02-floyd-warshall-all-pairs-shortest-path.c) |
| V | Implement N-Queens problem using backtracking algorithm | [01-n-queens-backtracking.c](unit-5/01-n-queens-backtracking.c) |
| V | Implement Travelling Salesperson problem using branch and bound approach | [02-tsp-branch-and-bound.c](unit-5/02-tsp-branch-and-bound.c) |

## How to Compile and Run

Every program runs with built-in sample data, so output is shown directly:

```bash
gcc -std=c11 -Wall unit-1/01-hash-collision-resolution.c -o program
./program
```

Replace the file path with any program from the table above. Sample output is also given at the bottom of each source file.

## Time Complexities

| Program | Time Complexity |
|---------|-----------------|
| Hash collision resolution | Average O(1) insert/search, worst O(n) |
| AVL tree insert/delete/search | O(log n) |
| Heap insert/extract | O(log n), peek O(1), build-heap O(n) |
| Merge sort | O(n log n) |
| Dijkstra (single source shortest path) | O(V²) with adjacency matrix |
| 0/1 Knapsack (DP) | O(n × W) |
| Floyd-Warshall (all pairs shortest path) | O(V³) |
| N-Queens (backtracking) | O(N!) worst case, pruned in practice |
| TSP (branch and bound) | O(n!) worst case, pruned by bound |
