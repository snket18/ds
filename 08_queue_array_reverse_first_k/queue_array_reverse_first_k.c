#include <stdio.h>
#include <stdlib.h>

typedef struct Queue {
    int *data;
    int front;   /* Index of first logical element. */
    int rear;    /* Index of last logical element; -1 when empty. */
    int size;    /* Number of elements currently in the queue. */
    int capacity;
} Queue;

int queue_init(Queue *q, int capacity) {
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

int enqueue(Queue *q, int value) {
    if (q == NULL || q->size == q->capacity) {
        return 0;
    }

    /* This assignment fills an initially empty array queue. */
    q->rear = (q->rear + 1) % q->capacity;
    q->data[q->rear] = value;
    q->size++;
    return 1;
}

int dequeue(Queue *q, int *value) {
    if (q == NULL || q->size == 0 || value == NULL) {
        return 0;
    }

    *value = q->data[q->front];
    q->front = (q->front + 1) % q->capacity;
    q->size--;
    if (q->size == 0) {
        q->rear = -1;
        q->front = 0;
    }
    return 1;
}

/*
 * Reverse the first K logical elements in-place.
 * Elements at logical positions K..size-1 keep their original order.
 * Returns 0 without changing the queue if K < 0 or K > size.
 */
int reverse_first_k(Queue *q, int k) {
    if (q == NULL || k < 0 || k > q->size) {
        return 0;
    }

    for (int i = 0; i < k / 2; i++) {
        int left_position = i;
        int right_position = k - 1 - i;
        int left_index = (q->front + left_position) % q->capacity;
        int right_index = (q->front + right_position) % q->capacity;

        int temp = q->data[left_index];
        q->data[left_index] = q->data[right_index];
        q->data[right_index] = temp;
    }

    return 1;
}

void print_queue(const Queue *q) {
    if (q == NULL || q->size == 0) {
        printf("(empty)\n");
        return;
    }

    for (int i = 0; i < q->size; i++) {
        int index = (q->front + i) % q->capacity;
        printf("%d%s", q->data[index], (i + 1 == q->size) ? "\n" : " ");
    }
}

void queue_destroy(Queue *q) {
    if (q != NULL) {
        free(q->data);
        q->data = NULL;
        q->front = q->rear = q->size = q->capacity = 0;
    }
}

int main(void) {
    int n;
    int k;
    Queue q;

    printf("Enter number of queue elements: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Enter a positive number of elements.\n");
        return 1;
    }

    if (!queue_init(&q, n)) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter %d integers in FIFO order: ", n);
    for (int i = 0; i < n; i++) {
        int value;
        if (scanf("%d", &value) != 1 || !enqueue(&q, value)) {
            printf("Invalid input.\n");
            queue_destroy(&q);
            return 1;
        }
    }

    printf("Enter K: ");
    if (scanf("%d", &k) != 1) {
        printf("Invalid K.\n");
        queue_destroy(&q);
        return 1;
    }

    printf("Original queue: ");
    print_queue(&q);

    if (!reverse_first_k(&q, k)) {
        printf("K must satisfy 0 <= K <= %d.\n", q.size);
        queue_destroy(&q);
        return 1;
    }

    printf("After reversing first K elements: ");
    print_queue(&q);

    queue_destroy(&q);
    return 0;
}
