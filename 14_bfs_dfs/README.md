# Question 14 — BFS and DFS with Intermediate States

## Explanation

This program runs **breadth-first search (BFS)** and **depth-first search (DFS)** on an undirected, unweighted graph represented by an adjacency matrix. Vertices are numbered `0..n-1`, and neighbors are checked in ascending order. A chosen starting vertex is used for both traversals. Disconnected vertices are not visited. Both searches print the final traversal order.

### BFS

BFS uses an array **queue**.

1. Mark `start` visited and enqueue it.
2. Dequeue one vertex `v` and output it.
3. Examine `v`'s neighbors in ascending order.
4. Mark each undiscovered neighbor visited and enqueue it immediately.
5. Repeat while the queue is not empty.

A vertex is marked **on discovery**, not on dequeue, so it cannot be inserted twice. Queue printing shows currently pending entries from `front -> back`. **Queue contents are printed after every processed step**, and `Visited nodes` is printed at that step. Initial state is printed as Step 0.

### DFS

DFS uses an explicit array **stack**.

1. Mark `start` visited and push it.
2. Pop one vertex `v` and output it.
3. Examine `v`'s neighbors.
4. Push undiscovered neighbors; mark them visited on pushing.
5. Repeat while the stack is not empty.

Neighbors are pushed in reverse ascending order in this implementation so lower-numbered neighbors are popped first when possible. Stack printing shows `bottom -> top`. **Stack contents are printed after every processed step**, with visited nodes. Initial state is printed as Step 0.

Exact order can depend on neighbor order, starting vertex, adjacency representation, whether visited marking occurs on discovery or output, and whether DFS is recursive or iterative. This program documents its conventions.

## Sample input

```text
4
4
0 1
0 2
1 2
2 3
0
```

## Sample output (abbreviated excerpts; actual program prints every step)

```text
--- BFS from 0 ---
Step 0 (initial):
Visited nodes: 0
Queue (front -> back): 0
Step 1: dequeue/visit 0
Visited nodes: 0 1 2
Queue (front -> back): 1 2
...
BFS traversal order: 0 1 2 3

--- DFS from 0 ---
Step 0 (initial):
Visited nodes: 0
Stack (bottom -> top): 0
Step 1: pop/visit 0
Visited nodes: 0 1 2
Stack (bottom -> top): 1 2
...
DFS traversal order: 0 1 2 3
```

For this graph, BFS order is `0 1 2 3`. DFS order with lower-numbered neighbors first is `0 1 2 3`. A different neighbor order can produce a different valid DFS order.

## Time complexity

Let `n` be number of vertices and `m` be number of edges. Building the matrix takes `O(n²)` space. Because every vertex is discovered at most once, BFS and DFS each take `O(n²)` time with an adjacency-matrix scan and `O(n)` extra traversal space. Printing `Visited nodes`, queue/stack contents, and initial/final order adds output-printing cost.

With adjacency lists, BFS and DFS each run in `O(n + m)` time and `O(n)` extra space. Output printing can add `O(n + m)` or more, depending on how many intermediate states are printed. Space for the original graph is separate.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra bfs_dfs.c -o bfs_dfs
./bfs_dfs
```
