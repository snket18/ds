#include <stdio.h>
#include <stdlib.h>

typedef struct StackNode {
    int data;
    struct StackNode *next;
} StackNode;

int is_empty(const StackNode *top) {
    return top == NULL;
}

/* Push value onto the stack. Returns 1 on success, 0 on allocation failure. */
int push(StackNode **top, int value) {
    StackNode *node = (StackNode *)malloc(sizeof(StackNode));
    if (node == NULL) {
        return 0;
    }

    node->data = value;
    node->next = *top;  /* New node points to the former top. */
    *top = node;
    return 1;
}

/* Pop the top value into *value. Returns 1 if a value was popped. */
int pop(StackNode **top, int *value) {
    if (top == NULL || *top == NULL || value == NULL) {
        return 0;
    }

    StackNode *old_top = *top;
    *value = old_top->data;
    *top = old_top->next;
    free(old_top);
    return 1;
}

/* Copy the top value into *value without changing the stack. */
int peek(const StackNode *top, int *value) {
    if (top == NULL || value == NULL) {
        return 0;
    }
    *value = top->data;
    return 1;
}

/* Display current stack contents from top to bottom. */
void display(const StackNode *top) {
    if (is_empty(top)) {
        printf("Stack is empty\n");
        return;
    }

    printf("Stack (top -> bottom): ");
    while (top != NULL) {
        printf("%d", top->data);
        top = top->next;
        printf(top == NULL ? "\n" : " -> ");
    }
}

void free_stack(StackNode *top) {
    while (top != NULL) {
        StackNode *next = top->next;
        free(top);
        top = next;
    }
}

int read_int(const char *prompt, int *value) {
    printf("%s", prompt);
    return scanf("%d", value) == 1;
}

int main(void) {
    StackNode *top = NULL;
    int choice;

    while (1) {
        printf("\n--- Stack Using Linked List ---\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Check empty\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            int value;
            if (!read_int("Enter value: ", &value)) {
                printf("Invalid value.\n");
                break;
            }
            printf(push(&top, value) ? "Pushed.\n" : "Memory allocation failed.\n");
        } else if (choice == 2) {
            int value;
            if (pop(&top, &value)) {
                printf("Popped value: %d\n", value);
            } else {
                printf("Cannot pop: stack is empty.\n");
            }
        } else if (choice == 3) {
            int value;
            if (peek(top, &value)) {
                printf("Top value: %d\n", value);
            } else {
                printf("Cannot peek: stack is empty.\n");
            }
        } else if (choice == 4) {
            display(top);
        } else if (choice == 5) {
            printf(is_empty(top) ? "Stack is empty.\n" : "Stack is not empty.\n");
        } else {
            printf("Unknown choice.\n");
        }
    }

    free_stack(top);
    return 0;
}
