# Question 3B — Insertion Sort: Shifts and Comparisons

## Explanation

This program sorts an integer array in ascending order using insertion sort. It prints the original array, sorted array, total element comparisons, and total shifts.

- **Comparison:** one check `a[j] > key`. Bound checks are not counted.
- **Shift:** one existing element moved one position to the right. Placement of `key` into its final position is not counted as a shift.
- A shifted element may count once for every position it moves across.

## Sample input

```text
5
5 4 3 2 1
```

## Sample output

```text
Enter number of elements: Enter 5 integers: Original array: 5 4 3 2 1
Sorted array: 1 2 3 4 5
Total comparisons: 10
Total shifts: 10
```

For `n` elements in reverse order, insertion sort performs `n(n - 1) / 2` comparisons and `n(n - 1) / 2` shifts. For an already sorted array, it performs `n - 1` unsuccessful comparisons and `0` shifts under the counting rules documented above.

## Time complexity

- **Best case:** `O(n)` time
- **Worst/average case:** `O(n²)` time
- **Space:** `O(1)`
- The printed `shifts` and `comparisons` are runtime counts, not separate complexity measures.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra insertion_sort_shifts_comparisons.c -o insertion_sort_shifts_comparisons
./insertion_sort_shifts_comparisons
```
