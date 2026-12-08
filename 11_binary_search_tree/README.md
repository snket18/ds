# Question 11 — Binary Search Tree Using Linked List

## Explanation

This menu-driven program implements a **binary search tree (BST)** whose nodes are individually allocated linked nodes. Each node contains an integer `key`, a `left` child pointer, and a `right` pointer.

For every node:

```text
left subtree keys < node key < right subtree keys
```

### Operations

- **Insert:** recursively place a new key in its correct subtree. Duplicate keys are ignored.
- **Delete:** remove a matching key.
  - Zero children: free the node.
  - One child: free the node and link its child.
  - Two children: replace its key with its **inorder successor** (minimum key in right subtree), then delete that successor.
- **Search:** return whether a key exists.
- **Inorder:** print `Left, Root, Right`; output is sorted ascending for a BST.
- **Preorder:** print `Root, Left, Right`.
- **Postorder:** print `Left, Right, Root`.
- **0:** exit; all nodes are freed recursively.

## Sample input

```text
1
50
1
30
1
70
1
20
1
40
1
60
1
80
4
3
50
2
30
4
0
```

## Sample output for the traversal/search operations

```text
Inorder: 20 30 40 50 60 70 80
Key found.
Inorder: 20 40 50 60 70 80
```

After inserting `50, 30, 70, 20, 40, 60, 80`, inorder traversal prints `20 30 40 50 60 70 80`. Searching for `50` succeeds. Deleting `30`, whose inorder successor is `40`, then prints `20 40 50 60 70 80`. Insertion messages and repeated menus are omitted here for readability.

## Time complexity

Let `n` be number of nodes and `h` be current tree height. `h = O(log n)` for a balanced tree but `h = O(n)` worst case; inserting sorted input can create a skewed tree.

| Operation | Average / balanced | Worst case | Space |
|---|---:|---:|---:|
| Search | `O(log n)` | `O(n)` | `O(1)` iterative search; `O(h)` if recursive |
| Insert | `O(log n)` | `O(n)` | `O(h)` recursion stack |
| Delete | `O(log n)` | `O(n)` | `O(h)` recursion stack |
| Inorder / Preorder / Postorder | `O(n)` | `O(n)` | `O(h)` recursion stack |
| Free tree | `O(n)` | `O(n)` | `O(h)` recursion stack |

Use Question 12 (AVL) when worst-case `O(log n)` search, insertion, and deletion-style height guarantees are required; this BST itself does not rebalance.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra binary_search_tree.c -o binary_search_tree
./binary_search_tree
```
