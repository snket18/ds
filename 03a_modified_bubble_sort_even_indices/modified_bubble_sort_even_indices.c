#include <stdio.h>
#include <stdlib.h>

/* Swap two integers. */
void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

/*
 * Bubble-sort only elements at even indices: 0, 2, 4, ...
 * Elements at odd indices are left untouched. The array is changed in-place.
 */
void modified_bubble_sort_even_indices(int a[], int n) {
    if (a == NULL || n <= 1) {
        return;
    }

    int even_count = (n + 1) / 2;

    for (int i = 0; i < even_count - 1; i++) {
        int swapped = 0;

        /* Even position j and j + 1 refer to array indices 2*j and 2*j + 2. */
        for (int j = 0; j < even_count - 1 - i; j++) {
            int left = 2 * j;
            int right = left + 2;

            if (a[left] > a[right]) {
                swap(&a[left], &a[right]);
                swapped = 1;
            }
        }

        if (!swapped) {
            break;  /* The even-indexed elements are already sorted. */
        }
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

    modified_bubble_sort_even_indices(a, n);

    printf("After sorting even indices: ");
    print_array(a, n);

    free(a);
    return 0;
}
