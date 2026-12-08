#include <stdio.h>
#include <stdlib.h>

typedef struct CircularQueue {
    int *data;
    int front;   /* Physical index of first logical element. */
    int rear;    /* Physical index of last logical element. */
    int size;    /* Number of stored elements. */
    int capacity;
} CircularQueue;

int circular_queue_init(CircularQueue *q, int capacity) {
    if (q == NULL || capacity <= 0) {
        return 0;
    }

    q->data = (int *)malloc((size_t)capacity * sizeof(int));
    if (q->data == NULL) {
        return 0;
    }

    q->front = 0;
    q->rear = -1;
    q->size = 0;
    q->capacity = capacity;
    return 1;
}

int circular_queue_enqueue(CircularQueue *q, int value) {
    if (q == NULL || q->size == q->capacity) {
        return 0;
    }

    q->rear = (q->rear + 1) % q->capacity;
    q->data[q->rear] = value;
    q->size++;
    return 1;
}

int circular_queue_dequeue(CircularQueue *q, int *value) {
    if (q == NULL || q->size == 0 || value == NULL) {
        return 0;
    }

    *value = q->data[q->front];
    q->front = (q->front + 1) % q->capacity;
    q->size--;
    if (q->size == 0) {
        q->front = 0;
        q->rear = -1;
    }
    return 1;
}

/*
 * Rotate logical queue contents right by K positions.
 * [1,2,3,4,5], K=2 -> [4,5,1,2,3].
 * K is reduced modulo size. Negative K rotates left, which is a convenience;
 * non-negative right rotation only requires 0 <= K < size after normalization.
 *
 * In a circular queue no element copying is needed: move front backwards
 * K places in the physical ring, then restore rear = front + size - 1.
 */
void rotate_right(CircularQueue *q, int k) {
    if (q == NULL || q->size == 0) {
        return;
    }

    int n = q->size;
    k %= n;
    if (k < 0) {
        k += n;
    }
    if (k == 0) {
        return;
    }

    q->front = (q->front + n - k + q->capacity) % q->capacity;
    q->rear = (q->front + n - 1) % q->capacity;
}

void print_circular_queue(const CircularQueue *q) {
    if (q == NULL || q->size == 0) {
        printf("(empty)\n");
        return;
    }

    for (int i = 0; i < q->size; i++) {
        int index = (q->front + i) % q->capacity;
        printf("%d%s", q->data[index], (i + 1 == q->size) ? "\n" : " ");
    }
}

void circular_queue_destroy(CircularQueue *q) {
    if (q != NULL) {
        free(q->data);
        q->data = NULL;
        q->front = q->rear = q->size = q->capacity = 0;
    }
}

int main(void) {
    int n;
    int k;
    CircularQueue q;

    printf("Enter number of queue elements: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Enter a positive number of elements.\n");
        return 1;
    }

    if (!circular_queue_init(&q, n)) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter %d integers in FIFO order: ", n);
    for (int i = 0; i < n; i++) {
        int value;
        if (scanf("%d", &value) != 1 || !circular_queue_enqueue(&q, value)) {
            printf("Invalid input.\n");
            circular_queue_destroy(&q);
            return 1;
        }
    }

    printf("Enter K (positions to rotate right): ");
    if (scanf("%d", &k) != 1) {
        printf("Invalid K.\n");
        circular_queue_destroy(&q);
        return 1;
    }

    printf("Original circular queue: ");
    print_circular_queue(&q);

    rotate_right(&q, k);

    printf("After rotating right by K positions: ");
    print_circular_queue(&q);

    circular_queue_destroy(&q);
    return 0;
}
