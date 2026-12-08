# Question 13 — Graph Using Adjacency Matrix and Adjacency List

## Explanation

This program builds the same **undirected, unweighted graph** in two representations and prints both.

Vertices are numbered `0` to `n - 1`. Each input edge `u v` connects `u` and `v`; no duplicate-edge check is performed. Invalid endpoints are rejected.

### Adjacency matrix

- `matrix[n][n]`; initially every cell is `0`.
- `matrix[u][v] = matrix[v][u] = 1` for an undirected edge `(u, v)`.
- `matrix[u][v] == 1` means an edge exists; `0` means no edge.
- A self-loop would set `matrix[u][u] = 1`.
- Memory is allocated dynamically and freed.

### Adjacency list

- `ListNode *adjacency_list[n]`; each bucket is a singly linked list.
- An undirected edge `(u, v)` adds `v` to `u`'s chain and `u` to `v`'s chain.
- `ListNode` contains `vertex` and `next`; no edge weights are stored.
- Nodes are appended in input order. Repeated input edges would create repeated list entries.
- Every allocated list node is freed.

## Sample input

```text
4
4
0 1
0 2
1 2
2 3
```

## Sample output

```text
Adjacency matrix (vertices 0..3):
   0 1 2 3
0: 1 1 1 0
1: 1 0 1 0
2: 1 1 0 1
3: 0 0 1 0

Adjacency list (vertices 0..3):
0: 1 -> 2
1: 0 -> 2
2: 0 -> 1 -> 3
3: 2
```

## Time complexity

Let `n` be number of vertices and `m` be number of edges.

| Representation | Space | Check whether `(u,v)` exists | Iterate neighbors of `u` | Add undirected edge |
|---|---:|---:|---:|---:|
| Adjacency matrix | `O(n²)` | `O(1)` | `O(n)` | `O(1)` |
| Adjacency list | `O(n + m)` | `O(degree(u))` | `O(degree(u))` | `O(1)` with append at tail plus `O(degree(u))`; `O(1)` with insertion at head |

This implementation uses **append at tail** for deterministic list order, so an insertion scans the destination chain. Printing costs `O(n²)` for the matrix and `O(n + m)` for the list.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra graph_adjacency_matrix_list.c -o graph_adjacency_matrix_list
./graph_adjacency_matrix_list
```
