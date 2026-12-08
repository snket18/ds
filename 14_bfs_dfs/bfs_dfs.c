#include <stdio.h>
#include <stdlib.h>

void print_visited(const int visited[], int n) {
    int any = 0;
    printf("Visited nodes: ");
    for (int i = 0; i < n; i++) {
        if (visited[i]) {
            printf("%d ", i);
            any = 1;
        }
    }
    if (!any) {
        printf("(none)");
    }
    printf("\n");
}

void print_queue_contents(const int queue[], int front, int back) {
    printf("Queue (front -> back): ");
    if (front >= back) {
        printf("(empty)\n");
        return;
    }
    for (int i = front; i < back; i++) {
        printf("%d%s", queue[i], (i + 1 == back) ? "\n" : " ");
    }
}

/* Print stack contents in storage order from bottom -> top. */
void print_stack_contents(const int stack[], int count) {
    printf("Stack (bottom -> top): ");
    if (count <= 0) {
        printf("(empty)\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("%d%s", stack[i], (i + 1 == count) ? "\n" : " ");
    }
}

void print_order(const int order[], int count) {
    if (count == 0) {
        printf("(empty)\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("%d%s", order[i], (i + 1 == count) ? "\n" : " ");
    }
}

/* Breadth-first search from start. Assumes adjacency matrix has n rows/columns. */
void bfs(int **matrix, int n, int start) {
    int *visited = (int *)calloc((size_t)n, sizeof(int));
    int *queue = (int *)malloc((size_t)n * sizeof(int));
    int *order = (int *)malloc((size_t)n * sizeof(int));
    if (visited == NULL || queue == NULL || order == NULL) {
        printf("Memory allocation failed.\n");
        free(visited);
        free(queue);
        free(order);
        return;
    }

    int front = 0;
    int back = 0;
    int order_count = 0;
    int step = 0;

    /* Discovering a vertex marks it immediately to prevent duplicate queue entries. */
    visited[start] = 1;
    queue[back++] = start;

    printf("\n--- BFS from %d ---\n", start);
    printf("Step 0 (initial):\n");
    print_visited(visited, n);
    print_queue_contents(queue, front, back);

    while (front < back) {
        int v = queue[front++];  /* Dequeue v. */
        order[order_count++] = v;
        step++;

        printf("\nStep %d: dequeue/visit %d\n", step, v);
        print_visited(visited, n);

        for (int u = 0; u < n; u++) {
            if (matrix[v][u] && !visited[u]) {
                visited[u] = 1;  /* Mark on discovery, not on output. */
                queue[back++] = u;
            }
        }

        print_queue_contents(queue, front, back);
    }

    printf("BFS traversal order: ");
    print_order(order, order_count);
    printf("\n");

    free(visited);
    free(queue);
    free(order);
}

/* Depth-first search from start using an explicit stack. */
void dfs(int **matrix, int n, int start) {
    int *visited = (int *)calloc((size_t)n, sizeof(int));
    int *stack = (int *)malloc((size_t)n * sizeof(int));
    int *order = (int *)malloc((size_t)n * sizeof(int));
    if (visited == NULL || stack == NULL || order == NULL) {
        printf("Memory allocation failed.\n");
        free(visited);
        free(stack);
        free(order);
        return;
    }

    int top = -1;
    int order_count = 0;
    int step = 0;

    /* Discovering a vertex marks it immediately to prevent duplicate stack entries. */
    visited[start] = 1;
    stack[++top] = start;  /* Push start. */

    printf("\n--- DFS from %d ---\n", start);
    printf("Step 0 (initial):\n");
    print_visited(visited, n);
    print_stack_contents(stack, top + 1);

    while (top >= 0) {
        int v = stack[top--];  /* Pop v. */
        order[order_count++] = v;
        step++;

        printf("\nStep %d: pop/visit %d\n", step, v);
        print_visited(visited, n);

        /* Push in reverse ascending order so lower-numbered neighbors pop first. */
        for (int u = n - 1; u >= 0; u--) {
            if (matrix[v][u] && !visited[u]) {
                visited[u] = 1;
                stack[++top] = u;
            }
        }

        print_stack_contents(stack, top + 1);
    }

    printf("DFS traversal order: ");
    print_order(order, order_count);
    printf("\n");

    free(visited);
    free(stack);
    free(order);
}

int main(void) {
    int n;
    int edge_count;
    int start;

    printf("Enter number of vertices: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Enter a positive number of vertices.\n");
        return 1;
    }

    int **matrix = (int **)calloc((size_t)n, sizeof(int *));
    if (matrix == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    for (int i = 0; i < n; i++) {
        matrix[i] = (int *)calloc((size_t)n, sizeof(int));
        if (matrix[i] == NULL) {
            printf("Memory allocation failed.\n");
            for (int j = 0; j < i; j++) {
                free(matrix[j]);
            }
            free(matrix);
            return 1;
        }
    }

    printf("Enter number of edges: ");
    if (scanf("%d", &edge_count) != 1 || edge_count < 0) {
        printf("Enter a non-negative number of edges.\n");
        for (int i = 0; i < n; i++) {
            free(matrix[i]);
        }
        free(matrix);
        return 1;
    }

    printf("Enter each undirected edge as: u v\n");
    for (int e = 0; e < edge_count; e++) {
        int u;
        int v;
        if (scanf("%d %d", &u, &v) != 2 || u < 0 || u >= n || v < 0 || v >= n) {
            printf("Invalid edge. Endpoints must be between 0 and %d.\n", n - 1);
            for (int i = 0; i < n; i++) {
                free(matrix[i]);
            }
            free(matrix);
            return 1;
        }
        matrix[u][v] = 1;
        matrix[v][u] = 1;
    }

    printf("Enter starting vertex: ");
    if (scanf("%d", &start) != 1 || start < 0 || start >= n) {
        printf("Starting vertex must be between 0 and %d.\n", n - 1);
        for (int i = 0; i < n; i++) {
            free(matrix[i]);
        }
        free(matrix);
        return 1;
    }

    bfs(matrix, n, start);
    dfs(matrix, n, start);

    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
    return 0;
}
