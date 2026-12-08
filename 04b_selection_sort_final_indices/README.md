# Question 4B — Selection Sort and Final Indices

## Explanation

This program sorts an array in ascending order with **selection sort**. Instead of returning only the sorted values, it returns a newly allocated array `original_to_final`:

```text
original_to_final[i] = final sorted position of original element i
```

The returned array is aligned with the **original** array. The original array is not modified. A separate output receives the sorted values. Original indices are swapped along with their values while sorting, allowing the final positions to be recovered.

For repeated equal values, different original elements are still tracked separately; which equal element appears first in sorted output follows this selection-sort run.

## Sample input

```text
4
4 2 3 1
```

## Sample output

```text
Enter number of elements: Enter 4 integers: Original array: 4 2 3 1
Sorted array: 1 2 3 4
Final indices (aligned with original array): 3 1 2 0
```

Explanation of the returned array for `[4, 2, 3, 1]`:

- Original `4` at index `0` finishes at final index `3`.
- Original `2` at index `1` finishes at final index `1`.
- Original `3` at index `2` finishes at final index `2`.
- Original `1` at index `3` finishes at final index `0`.

## Time complexity

- **Time:** `O(n²)` best, average, and worst case
- **Space:** `O(n)` for sorted output, `O(n)` internal tracking, and `O(n)` returned array; sorting itself needs `O(1)` extra space if no outputs are requested.
- **Comparisons:** `n(n - 1) / 2`

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra selection_sort_final_indices.c -o selection_sort_final_indices
./selection_sort_final_indices
```
