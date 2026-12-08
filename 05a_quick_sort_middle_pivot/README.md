# Question 5A — Quick Sort with Middle-Element Pivot

## Explanation

This recursive quicksort sorts integers in ascending order. For every current subarray `a[low..high]`, the pivot value is chosen as the **middle element**:

```c
pivot = a[(low + high) / 2];
```

Hoare partitioning rearranges elements around the pivot value. The two resulting subarrays are sorted recursively. The implementation also handles equal values. It does not require the pivot to remain at a fixed physical index.

## Sample input

```text
7
10 7 8 9 1 5 3
```

## Sample output

```text
Enter number of elements: Enter 7 integers: Original array: 10 7 8 9 1 5 3
Sorted array: 1 3 5 7 8 9 10
```

## Time complexity

- **Best/average case:** `O(n log n)`
- **Worst case:** `O(n²)`, such as consistently poor pivot partitions
- **Space:** `O(log n)` average recursion-stack space; `O(n)` worst case
- **In-place partitioning:** no extra element array is allocated
- Middle-position pivot selection does not guarantee `O(n log n)` worst-case time.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra quick_sort_middle_pivot.c -o quick_sort_middle_pivot
./quick_sort_middle_pivot
```
