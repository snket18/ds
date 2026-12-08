# Question 7B — Stack Using Linked List

## Explanation

This menu-driven program implements a **stack** (LIFO) with singly linked-list nodes. There is no fixed capacity. `top` points to the most recently pushed node.

Operations:

- **Push:** allocate a node, place its `next` pointer at the current `top`, and make it the new `top`.
- **Pop:** remove and free the current `top`, return its integer value, and restore the previous node.
- **Peek:** return the current `top` value without changing links.
- **Display:** show contents from top to bottom.
- **Check empty:** test whether `top == NULL`.
- **0:** exit; all remaining nodes are freed.

Attempting to pop or peek an empty stack is reported safely. All insertion, removal, and display outputs are deterministic.

## Sample input

```text
1
10
1
20
1
30
4
3
2
4
0
```

## Sample output

```text
Pushed.
Pushed.
Pushed.
Stack (top -> bottom): 30 -> 20 -> 10
Top value: 30
Popped value: 30
Stack (top -> bottom): 20 -> 10
```

Repeated menu prompts are omitted above for readability; the actual program prints the menu after each operation.

## Time complexity

- **Push:** `O(1)`
- **Pop:** `O(1)`
- **Peek:** `O(1)`
- **Check empty:** `O(1)`
- **Display `n` nodes:** `O(n)`
- **Free entire stack:** `O(n)`
- **Space:** `O(n)` total for `n` stored nodes; `O(1)` extra per operation
- Unlike array-stack implementations, pushes do not require resizing or shifting.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra stack_linked_list.c -o stack_linked_list
./stack_linked_list
```
