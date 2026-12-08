# Question 12 — AVL Tree

## Explanation

This program implements an **AVL tree** with linked BST nodes. Insert keys; duplicate keys are ignored. Every node stores a height, which is updated on return. If insertion leaves any node with balance factor `-2` or `+2`, a rotation restores AVL balance.

```text
balance_factor = height(left) - height(right)
```

AVL-balanced means every node has balance factor `-1`, `0`, or `+1`. An empty child has height `0`; a leaf has height `1`.

### Rotation cases

| Case | Where insertion occurred | Rotation | Primitive rotations |
|---|---|---|---:|
| **LL** | left child's left subtree | `LL; Right Rotation`: `rotate_right(node)` | 1 |
| **LR** | left child's right subtree | `LR; Left-Right Rotation`: `node->left = rotate_left(node->left); rotate_right(node)` | 2 |
| **RR** | right child's right subtree | `RR; Left Rotation`: `rotate_left(node)` | 1 |
| **RL** | right child's left subtree | `RL; Right-Left Rotation`: `node->right = rotate_right(node->right); rotate_left(node)` | 2 |

One insertion can require one rebalancing case. LL/RR use one primitive rotation; LR/RL use two. Rotations are `O(1)` pointer/height changes.

### Output after every insertion

- `Inserting X`
- Any `LL`, `LR`, `RR`, or `RL` imbalance and which rotation is required/performed, including the node.
- `AVL-balanced after insertion: YES` or `NO`.
- If `NO`, the first unbalanced node and `required_rotation`.
- Rotations added during this insertion, or `Rotation performed: none`.
- `Inserting a duplicate` is safe: no new node is added.

A correct AVL insertion rebalances before returning, so post-insertion `AVL-balanced` should print `YES`. The `NO` branch reports what rotation would be needed if an unbalanced tree is encountered.

### Final output

```text
Total rotations required/performed: N
Inorder traversal: ...
```

`N` counts actual primitive rotations required/performed to restore balance. `N = +1` for LL/RR and `N = +2` for LR/RL per triggered insertion. Inorder output is sorted because the underlying tree is a BST.

## Sample input

```text
5
10
5
3
7
12
```

## Sample output

```text
Inserting 10
AVL-balanced after insertion: YES
Rotation performed: none

Inserting 5
AVL-balanced after insertion: YES
Rotation performed: none

Inserting 3
  Rotation at node 10: LL; Right Rotation
AVL-balanced after insertion: YES
Additional rotations performed this insertion: 1

Inserting 7
AVL-balanced after insertion: YES
Rotation performed: none

Inserting 12
AVL-balanced after insertion: YES
Rotation performed: none

Total rotations required/performed: 1
Inorder traversal: 3 5 7 10 12
```

For `10 5 3`, insertion of `3` requires **LL / Right Rotation**. For `10 5 7`, it requires **LR / Left-Right Rotation**. For `10 15 20`, insertion of `20` requires **RR / Left Rotation**. For `10 15 12`, insertion of `12` requires **RL / Right-Left Rotation**.

## Time complexity

- **AVL insertion:** `O(log n)` worst case for `n` keys.
- **Rotation:** `O(1)`; LR and RL use two `O(1)` rotations.
- **Inserting `n` keys:** `O(n log n)`.
- **Inorder traversal:** `O(n)`.
- **Space:** `O(n)` nodes; `O(log n)` recursion-stack space per insertion.
- This program additionally runs a simple whole-tree `is_avl_balanced` verifier after every insertion to print the requested status. That verification costs `O(n)` per insertion (`O(n²)` total across `n` insertions); it is not required for AVL insertion's `O(log n)` rebalancing itself. Stored node heights make insertion's own balance checks `O(1)`.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra avl_tree.c -o avl_tree
./avl_tree
```
