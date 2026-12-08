#include <stdio.h>
#include <stdlib.h>

/*
 * Insertion sort in ascending order.
 *
 * comparisons counts only comparisons between array values, namely a[j] > key.
 * shifts counts how many existing array elements are moved one position right.
 * Bound checks such as j >= 0 are not counted as element comparisons.
 * Placement of key itself is not counted as a shift.
 */
void insertion_sort_count(int a[], int n, long *comparisons, long *shifts) {
    *comparisons = 0;
    *shifts = 0;

    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;

        while (j >= 0) {
            (*comparisons)++;
            if (a[j] > key) {
                a[j + 1] = a[j];  /* Shift a[j] one position to the right. */
                (*shifts)++;
                j--;
            } else {
                break;
            }
        }

        a[j + 1] = key;
    }
}

void print_array(const int a[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d%s", a[i], (i + 1 == n) ? "\n" : " ");
    }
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

    printf("Original array: ");
    print_array(a, n);

    long comparisons = 0;
    long shifts = 0;
    insertion_sort_count(a, n, &comparisons, &shifts);

    printf("Sorted array: ");
    print_array(a, n);
    printf("Total comparisons: %ld\n", comparisons);
    printf("Total shifts: %ld\n", shifts);

    free(a);
    return 0;
}
