# Question 3A — Modified Bubble Sort on Even Indices

## Explanation

This program applies bubble sort only to elements at **even array indices** `0, 2, 4, ...`. Values at odd indices remain in their original positions. The sorted even-indexed values are placed back into the even-indexed positions in ascending order. The array is modified in-place.

For `k = ceil(n / 2)` even-indexed elements, ordinary bubble sort requires at most `k(k - 1) / 2` comparisons.

## Sample input

```text
8
9 1 8 2 7 3 6 4
```

## Sample output

```text
Enter number of elements: Enter 8 integers: Original array: 9 1 8 2 7 3 6 4
After sorting even indices: 6 1 7 2 8 3 9 4
```

Only positions `0, 2, 4, 6` changed. Positions `1, 3, 5, 7` retained `1, 2, 3, 4`.

## Time complexity

- **Best case:** `O(n)` when the even-indexed elements are already sorted.
- **Worst/average case:** `O(n²)`
- **Space:** `O(1)`

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra modified_bubble_sort_even_indices.c -o modified_bubble_sort_even_indices
./modified_bubble_sort_even_indices
```
