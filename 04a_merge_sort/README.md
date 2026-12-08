# Question 4A — Merge Sort

## Explanation

Merge sort recursively divides an array into two halves, sorts each half, and merges the sorted halves. The implementation sorts in ascending order in-place in the caller's array but uses one temporary array internally. It is **stable** because equal elements take values from the left run first.

## Sample input

```text
7
38 27 43 3 9 82 10
```

## Sample output

```text
Enter number of elements: Enter 7 integers: Original array: 38 27 43 3 9 82 10
Sorted array: 3 9 10 27 38 43 82
```

## Time complexity

- **Time:** `O(n log n)` best, average, and worst case
- **Space:** `O(n)` temporary space, plus `O(log n)` recursion-stack space
- **Recurrence:** `T(n) = 2T(n / 2) + O(n)`

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra merge_sort.c -o merge_sort
./merge_sort
```
