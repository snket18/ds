#include <stdio.h>
#include <stdlib.h>

/*
 * Find the length of the longest bitonic subarray.
 * A bitonic subarray first strictly increases and then strictly decreases.
 * Purely increasing and purely decreasing subarrays are also accepted.
 */
int longest_bitonic_subarray(const int a[], int n) {
    if (a == NULL || n <= 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }

    /* inc[i] = length of strictly increasing run ending at i. */
    int *inc = (int *)malloc((size_t)n * sizeof(int));
    /* dec[i] = length of strictly decreasing run starting at i. */
    int *dec = (int *)malloc((size_t)n * sizeof(int));

    if (inc == NULL || dec == NULL) {
        free(inc);
        free(dec);
        return -1;
    }

    inc[0] = 1;
    for (int i = 1; i < n; i++) {
        inc[i] = (a[i - 1] < a[i]) ? inc[i - 1] + 1 : 1;
    }

    dec[n - 1] = 1;
    for (int i = n - 2; i >= 0; i--) {
        dec[i] = (a[i] > a[i + 1]) ? dec[i + 1] + 1 : 1;
    }

    int longest = 1;
    for (int i = 0; i < n; i++) {
        /* Put the peak of the bitonic subarray at i. */
        int length = inc[i] + dec[i] - 1;
        if (length > longest) {
            longest = length;
        }
    }

    free(inc);
    free(dec);
    return longest;
}

int main(void) {
    int n;
    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Enter a positive number of elements.\n");
        return 1;
    }

    int *a = (int *)malloc((size_t)n * sizeof(int));
    if (a == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter %d integers: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            printf("Invalid input.\n");
            free(a);
            return 1;
        }
    }

    int answer = longest_bitonic_subarray(a, n);
    if (answer < 0) {
        printf("Memory allocation failed.\n");
        free(a);
        return 1;
    }

    printf("Length of longest bitonic subarray: %d\n", answer);
    free(a);
    return 0;
}
