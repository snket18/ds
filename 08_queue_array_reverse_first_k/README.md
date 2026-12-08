# Question 8 — Queue Using Array: Reverse First K Elements

## Explanation

This program implements a **queue using a circular array** in FIFO order. It reads `n` integers and a value `K`, then reverses only the first `K` logical elements **in-place**.

For a queue `[1, 2, 3, 4, 5, 6]` and `K = 3`, output is `[3, 2, 1, 4, 5, 6]`. The remaining elements keep their original order. The operation swaps pairs inside the first `K` positions; it does not shift or reverse the rest. `K = 0` makes no change, and `K = n` reverses the whole queue. `K` outside `0..n` is rejected.

The `front`, `rear`, `size`, and `capacity` fields track the queue; printing and swapping follow logical queue order, including when physical positions wrap around in the circular array.

## Sample input

```text
6
1 2 3 4 5 6
3
```

## Sample output

```text
Enter number of queue elements: Enter 6 integers in FIFO order: Enter K: Original queue: 1 2 3 4 5 6
After reversing first K elements: 3 2 1 4 5 6
```

## Time complexity

- **Reverse first K:** `O(K)` time, `O(1)` extra space; exactly `floor(K / 2)` swaps
- **Build queue `n` elements:** `O(n)`
- **Print queue:** `O(n)`
- **Space:** `O(n)` for queue storage
- All array reversals are in-place; no temporary K-element copy or stack is used.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra queue_array_reverse_first_k.c -o queue_array_reverse_first_k
./queue_array_reverse_first_k
```
