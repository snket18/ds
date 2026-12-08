# Question 5B — Heap Sort and Display First K Elements

## Explanation

The program uses **heap sort** to sort an array in ascending order. It builds a max-heap, repeatedly swaps the maximum with the last unsorted element, and restores heap order. It prints the first `K` elements of the sorted array.

- `K < 0` is treated as `0`.
- `K > n` is treated as `n`.
- `K = 0` prints `(empty)`.
- The full sorted array is also printed for verification; the required first-K output is printed separately.

If a problem instead means “find the K largest elements,” use a K-sized min-heap or stop heap sort after K extractions; this implementation follows the wording “Heap Sort and Display the First K Elements” in ascending sorted order.

## Sample input

```text
6
9 4 7 1 8 2
3
```

## Sample output

```text
Enter number of elements: Enter 6 integers: Enter K: Original array: 9 4 7 1 8 2
Sorted array: 1 2 4 7 8 9
First K elements: 1 2 4
```

## Time complexity

- **Heap sort time:** `O(n log n)` best, average, and worst case
- **Display first K:** `O(K)`
- **Overall time:** `O(n log n + K)`, which is `O(n log n)` because `K <= n` after clamping
- **Space:** `O(log n)` recursion-stack space in `heapify`; `O(1)` extra element storage
- To output only the first K sorted elements rather than fully sort first, a K-element heap can reduce work; this program performs full heap sort first.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra heap_sort_first_k.c -o heap_sort_first_k
./heap_sort_first_k
```
