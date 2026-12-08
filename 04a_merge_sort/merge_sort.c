#include <stdio.h>
#include <stdlib.h>

/* Merge two adjacent sorted ranges [left, mid] and [mid + 1, right]. */
void merge(int a[], int left, int mid, int right, int temp[]) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {  /* <= preserves stability. */
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = a[i++];
    }
    while (j <= right) {
        temp[k++] = a[j++];
    }

    for (i = left; i <= right; i++) {
        a[i] = temp[i];
    }
}

void merge_sort_recursive(int a[], int left, int right, int temp[]) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    merge_sort_recursive(a, left, mid, temp);
    merge_sort_recursive(a, mid + 1, right, temp);
    merge(a, left, mid, right, temp);
}

/* Sort a[0..n-1] in ascending order. */
void merge_sort(int a[], int n) {
    if (a == NULL || n <= 1) {
        return;
    }

    int *temp = (int *)malloc((size_t)n * sizeof(int));
    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    merge_sort_recursive(a, 0, n - 1, temp);
    free(temp);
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

    merge_sort(a, n);

    printf("Sorted array: ");
    print_array(a, n);

    free(a);
    return 0;
}
