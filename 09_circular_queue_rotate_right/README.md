# Question 9 — Rotate a Circular Queue Right by K Positions

## Explanation

This program implements a **circular queue** using an array. It rotates the current logical FIFO order to the right by `K` positions without changing which values are stored.

A right rotation moves the last `K mod n` elements to the front while preserving their relative order; all other elements shift right and keep their relative order.

```text
[1, 2, 3, 4, 5], K = 2 -> [4, 5, 1, 2, 3]
[1, 2, 3, 4, 5], K = 7 -> [4, 5, 1, 2, 3]   // K mod n = 2
```

Rotation is implemented by moving `front` backwards `K` positions in the physical ring and restoring `rear`. No temporary array and no element shifts are required. `K = 0` or `K = n` leaves output order unchanged. `K` is reduced with `k %= n`. Negative `K`, although not required, rotates left after C-style remainder normalization.

## Sample input

```text
5
1 2 3 4 5
2
```

## Sample output

```text
Enter number of queue elements: Enter 5 integers in FIFO order: Enter K (positions to rotate right): Original circular queue: 1 2 3 4 5
After rotating right by K positions: 4 5 1 2 3
```

## Time complexity

- **Rotation:** `O(1)` time and `O(1)` extra space
- **Build queue `n` elements:** `O(n)`
- **Print queue `n` elements:** `O(n)`
- **Space:** `O(n)` for circular-array storage
- If implemented by physically moving array elements instead of adjusting `front`, in-place reversal can still be `O(1)` extra space but `O(n)` time; this implementation takes advantage of circular-queue structure.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra circular_queue_rotate_right.c -o circular_queue_rotate_right
./circular_queue_rotate_right
```
