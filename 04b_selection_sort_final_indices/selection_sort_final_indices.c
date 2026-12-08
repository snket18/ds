#include <stdio.h>
#include <stdlib.h>

/*
 * Sort a copy in ascending order with selection sort.
 *
 * Returns a newly allocated array original_to_final. For original index i,
 * original_to_final[i] is the element's final index in sorted output.
 * If sorted is not NULL, sorted receives the sorted values.
 * Caller must free the returned array.
 */
int *selection_sort_with_final_indices(const int original[], int n, int sorted[]) {
    if (original == NULL || n < 0) {
        return NULL;
    }
    if (n == 0) {
        int *empty = (int *)malloc(1);  /* A valid allocation for an empty result. */
        return empty;
    }

    int *a = (int *)malloc((size_t)n * sizeof(int));
    int *where = (int *)malloc((size_t)n * sizeof(int));
    int *original_to_final = (int *)malloc((size_t)n * sizeof(int));

    if (a == NULL || where == NULL || original_to_final == NULL) {
        free(a);
        free(where);
        free(original_to_final);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        a[i] = original[i];
        where[i] = i;  /* Original index currently at this array position. */
    }

    for (int i = 0; i < n - 1; i++) {
        int min_pos = i;

        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[min_pos]) {
                min_pos = j;
            }
        }

        if (min_pos != i) {
            int temp_value = a[i];
            a[i] = a[min_pos];
            a[min_pos] = temp_value;

            int temp_index = where[i];
            where[i] = where[min_pos];
            where[min_pos] = temp_index;
        }
    }

    for (int final_pos = 0; final_pos < n; final_pos++) {
        int original_index = where[final_pos];
        original_to_final[original_index] = final_pos;
    }

    if (sorted != NULL) {
        for (int i = 0; i < n; i++) {
            sorted[i] = a[i];
        }
    }

    free(a);
    free(where);
    return original_to_final;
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
    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Enter a positive number of elements.\n");
        return 1;
    }

    int *original = (int *)malloc((size_t)n * sizeof(int));
    int *sorted = (int *)malloc((size_t)n * sizeof(int));
    if (original == NULL || sorted == NULL) {
        printf("Memory allocation failed.\n");
        free(original);
        free(sorted);
        return 1;
    }

    printf("Enter %d integers: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &original[i]) != 1) {
            printf("Invalid input.\n");
            free(original);
            free(sorted);
            return 1;
        }
    }

    int *original_to_final = selection_sort_with_final_indices(original, n, sorted);
    if (original_to_final == NULL) {
        printf("Memory allocation failed.\n");
        free(original);
        free(sorted);
        return 1;
    }

    printf("Original array: ");
    print_array(original, n);
    printf("Sorted array: ");
    print_array(sorted, n);
    printf("Final indices (aligned with original array): ");
    print_array(original_to_final, n);

    free(original);
    free(sorted);
    free(original_to_final);
    return 0;
}
