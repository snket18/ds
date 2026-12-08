# Question 6 — Implement a Linked List

## Explanation

This menu-driven program implements a **singly linked list** of integers. Nodes are allocated with `malloc`; `next` pointers link them in order. All allocated nodes are freed before exit.

Operations:

1. **Insert at beginning** — add a node before the current head.
2. **Insert at end** — append a node after the last node.
3. **Insert at position** — insert at a 1-based position `1..length + 1`.
4. **Delete value** — remove the first matching node.
5. **Search value** — print the 1-based position of the first match or report not found.
6. **Display** — print `value -> value -> NULL`.
7. Choose **0** to exit.

## Sample input

```text
1
10
1
20
3
30
3
4
20
5
10
6
0
```

## Sample output

```text
--- Linked List Menu ---
1. Insert at beginning
2. Insert at end
3. Insert at position
4. Delete value
5. Search value
6. Display
0. Exit
Enter choice: Enter value: Inserted.
...
List: 10 -> 30 -> NULL
...
Value found at position 1.
...
List: 10 -> 30 -> NULL
```

Relevant output lines are shown; `...` only omits repeated menus and earlier `Inserted`/`Deleted` messages. The actual program prints the menu after every operation.

Sample operations:

1. Insert `10` at beginning -> `[10]`
2. Insert `20` at beginning -> `[20, 10]`
3. Insert `30` at position `3` -> `[20, 10, 30]`
4. Delete `20` -> `[10, 30]`
5. Search `10` -> found at position `1`
6. Display -> `10 -> 30 -> NULL`

## Time complexity

Let `n` be the current number of nodes.

| Operation | Time | Space |
|---|---:|---:|
| Insert at beginning | `O(1)` | `O(1)` |
| Insert at end | `O(n)` | `O(1)` |
| Insert at position | `O(n)` | `O(1)` |
| Delete value | `O(n)` | `O(1)` |
| Search | `O(n)` | `O(1)` |
| Display | `O(n)` | `O(1)` |
| Free entire list | `O(n)` | `O(1)` |

Each stored integer node itself uses `O(1)` memory; `n` nodes use `O(n)` total memory.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra linked_list.c -o linked_list
./linked_list
```
