#include <stdio.h>
#include <stdlib.h>

void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

/*
 * Recursive quicksort. The pivot value is the middle element of the
 * current subarray: pivot = a[(low + high) / 2].
 * Hoare partitioning is used; equal values are safe.
 */
void quick_sort_recursive(int a[], int low, int high) {
    if (low >= high) {
        return;
    }

    int pivot = a[(low + high) / 2];
    int i = low;
    int j = high;

    while (i <= j) {
        while (a[i] < pivot) {
            i++;
        }
        while (a[j] > pivot) {
            j--;
        }

        if (i <= j) {
            swap(&a[i], &a[j]);
            i++;
            j--;
        }
    }

    if (low < j) {
        quick_sort_recursive(a, low, j);
    }
    if (i < high) {
        quick_sort_recursive(a, i, high);
    }
}

void quick_sort(int a[], int n) {
    if (a == NULL || n <= 1) {
        return;
    }
    quick_sort_recursive(a, 0, n - 1);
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

    quick_sort(a, n);

    printf("Sorted array: ");
    print_array(a, n);

    free(a);
    return 0;
}
