# Question 2 — Find the Length of Bitonic Subarray

## Explanation

A **bitonic subarray** first strictly increases and then strictly decreases. A subarray that is only increasing or only decreasing is also accepted. The program finds the **longest** bitonic subarray.

For every position `i`, the program calculates:

- `inc[i]`: length of a strictly increasing run ending at `i`.
- `dec[i]`: length of a strictly decreasing run starting at `i`.

If `i` is the peak, the bitonic length with that peak is `inc[i] + dec[i] - 1`. The largest value is printed. Equal adjacent values do not belong to a strictly bitonic run.

## Sample input

```text
9
1 2 3 4 5 4 3 2 1
```

## Sample output

```text
Enter number of elements: Enter 9 integers: Length of longest bitonic subarray: 9
```

## Time complexity

- **Time:** `O(n)`
- **Space:** `O(n)`

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra bitonic_subarray.c -o bitonic_subarray
./bitonic_subarray
```
