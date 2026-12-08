#include <stdio.h>
#include <stdlib.h>

void swap(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

/* Maintain a max-heap rooted at i inside a[0..heap_size-1]. */
void heapify(int a[], int heap_size, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heap_size && a[left] > a[largest]) {
        largest = left;
    }
    if (right < heap_size && a[right] > a[largest]) {
        largest = right;
    }

    if (largest != i) {
        swap(&a[i], &a[largest]);
        heapify(a, heap_size, largest);
    }
}

/* Sort a[0..n-1] in ascending order using heap sort. */
void heap_sort(int a[], int n) {
    if (a == NULL || n <= 1) {
        return;
    }

    /* Build a max-heap. */
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(a, n, i);
    }

    /* Repeatedly move the current maximum to the end. */
    for (int end = n - 1; end > 0; end--) {
        swap(&a[0], &a[end]);
        heapify(a, end, 0);
    }
}

void print_array(const int a[], int n) {
    if (n == 0) {
        printf("(empty)\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("%d%s", a[i], (i + 1 == n) ? "\n" : " ");
    }
}

int main(void) {
    int n;
    int k;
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

    printf("Enter K: ");
    if (scanf("%d", &k) != 1) {
        printf("Invalid K.\n");
        free(a);
        return 1;
    }

    if (k < 0) {
        k = 0;
    }
    if (k > n) {
        k = n;
    }

    printf("Original array: ");
    print_array(a, n);

    heap_sort(a, n);

    printf("Sorted array: ");
    print_array(a, n);
    printf("First K elements: ");
    print_array(a, k);  /* Prints only K elements; full array above verifies heap sort. */

    free(a);
    return 0;
}
