#include <stdio.h>
#include <stdlib.h>

typedef struct ListNode {
    int vertex;
    struct ListNode *next;
} ListNode;

/* Append vertex to the end of an adjacency-list chain. */
int list_append(ListNode **head, int vertex) {
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));
    if (node == NULL) {
        return 0;
    }
    node->vertex = vertex;
    node->next = NULL;

    if (*head == NULL) {
        *head = node;
        return 1;
    }

    ListNode *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = node;
    return 1;
}

void list_add_edge(ListNode **adjacency_list, int u, int v) {
    /* Edges are undirected; no duplicate check is performed. */
    if (!list_append(&adjacency_list[u], v) || !list_append(&adjacency_list[v], u)) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
}

void matrix_add_edge(int **matrix, int u, int v) {
    /* Undirected edge: symmetric matrix entries. */
    matrix[u][v] = 1;
    matrix[v][u] = 1;
}

void print_matrix(int **matrix, int n) {
    printf("\nAdjacency matrix (vertices 0..%d):\n", n - 1);
    printf("   ");
    for (int j = 0; j < n; j++) {
        printf("%d ", j);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%d: ", i);
        for (int j = 0; j < n; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void print_list(ListNode **adjacency_list, int n) {
    printf("\nAdjacency list (vertices 0..%d):\n", n - 1);
    for (int i = 0; i < n; i++) {
        printf("%d: ", i);
        ListNode *current = adjacency_list[i];
        if (current == NULL) {
            printf("(none)");
        }
        while (current != NULL) {
            printf("%d", current->vertex);
            current = current->next;
            printf(current == NULL ? "" : " -> ");
        }
        printf("\n");
    }
}

void free_list_nodes(ListNode *head) {
    while (head != NULL) {
        ListNode *next = head->next;
        free(head);
        head = next;
    }
}

int main(void) {
    int n;
    int edge_count;

    printf("Enter number of vertices: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Enter a positive number of vertices.\n");
        return 1;
    }

    printf("Enter number of edges: ");
    if (scanf("%d", &edge_count) != 1 || edge_count < 0) {
        printf("Enter a non-negative number of edges.\n");
        return 1;
    }

    /* Allocate matrix rows and columns; every cell starts as 0. */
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

    ListNode **adjacency_list = (ListNode **)calloc((size_t)n, sizeof(ListNode *));
    if (adjacency_list == NULL) {
        printf("Memory allocation failed.\n");
        for (int i = 0; i < n; i++) {
            free(matrix[i]);
        }
        free(matrix);
        return 1;
    }

    printf("Enter each edge as: u v  (vertices are numbered 0..%d)\n", n - 1);
    for (int e = 0; e < edge_count; e++) {
        int u;
        int v;
        if (scanf("%d %d", &u, &v) != 2 || u < 0 || u >= n || v < 0 || v >= n) {
            printf("Invalid edge. Each endpoint must be between 0 and %d.\n", n - 1);
            /* Cleanup before returning. */
            for (int i = 0; i < n; i++) {
                free(matrix[i]);
                free_list_nodes(adjacency_list[i]);
            }
            free(matrix);
            free(adjacency_list);
            return 1;
        }

        /* Build identical undirected graph in both representations. */
        matrix_add_edge(matrix, u, v);
        list_add_edge(adjacency_list, u, v);
    }

    print_matrix(matrix, n);
    print_list(adjacency_list, n);

    for (int i = 0; i < n; i++) {
        free(matrix[i]);
        free_list_nodes(adjacency_list[i]);
    }
    free(matrix);
    free(adjacency_list);
    return 0;
}
