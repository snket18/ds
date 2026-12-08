#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *create_node(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        return NULL;
    }
    node->data = value;
    node->next = NULL;
    return node;
}

int list_length(const Node *head) {
    int length = 0;
    while (head != NULL) {
        length++;
        head = head->next;
    }
    return length;
}

int insert_beginning(Node **head, int value) {
    Node *node = create_node(value);
    if (node == NULL) {
        return 0;
    }
    node->next = *head;
    *head = node;
    return 1;
}

int insert_end(Node **head, int value) {
    Node *node = create_node(value);
    if (node == NULL) {
        return 0;
    }

    if (*head == NULL) {
        *head = node;
        return 1;
    }

    Node *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = node;
    return 1;
}

/* Position is 1-based. Valid insertion positions are 1..length + 1. */
int insert_at_position(Node **head, int value, int position) {
    int length = list_length(*head);
    if (position < 1 || position > length + 1) {
        return 0;
    }

    if (position == 1) {
        return insert_beginning(head, value);
    }
    if (position == length + 1) {
        return insert_end(head, value);
    }

    Node *node = create_node(value);
    if (node == NULL) {
        return 0;
    }

    Node *current = *head;
    for (int i = 1; i < position - 1; i++) {
        current = current->next;
    }

    node->next = current->next;
    current->next = node;
    return 1;
}

/* Delete the first occurrence of value. Returns 1 if found. */
int delete_value(Node **head, int value) {
    Node *current = *head;
    Node *previous = NULL;

    while (current != NULL && current->data != value) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        return 0;
    }

    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }

    free(current);
    return 1;
}

/* Return the 1-based position of the first occurrence, or -1. */
int search(const Node *head, int value) {
    int position = 1;
    while (head != NULL) {
        if (head->data == value) {
            return position;
        }
        head = head->next;
        position++;
    }
    return -1;
}

void display(const Node *head) {
    if (head == NULL) {
        printf("Empty list\n");
        return;
    }

    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

void free_list(Node *head) {
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

int read_int(const char *prompt, int *value) {
    printf("%s", prompt);
    return scanf("%d", value) == 1;
}

int main(void) {
    Node *head = NULL;
    int choice;

    while (1) {
        printf("\n--- Linked List Menu ---\n");
        printf("1. Insert at beginning\n");
        printf("2. Insert at end\n");
        printf("3. Insert at position\n");
        printf("4. Delete value\n");
        printf("5. Search value\n");
        printf("6. Display\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        if (choice == 0) {
            break;
        } else if (choice == 1 || choice == 2) {
            int value;
            if (!read_int("Enter value: ", &value)) {
                printf("Invalid value.\n");
                break;
            }
            int ok = (choice == 1) ? insert_beginning(&head, value)
                                   : insert_end(&head, value);
            printf(ok ? "Inserted.\n" : "Memory allocation failed.\n");
        } else if (choice == 3) {
            int value;
            int position;
            if (!read_int("Enter value: ", &value) ||
                !read_int("Enter position (1-based): ", &position)) {
                printf("Invalid input.\n");
                break;
            }
            if (insert_at_position(&head, value, position)) {
                printf("Inserted.\n");
            } else {
                printf("Invalid position or memory allocation failed.\n");
            }
        } else if (choice == 4) {
            int value;
            if (!read_int("Enter value to delete: ", &value)) {
                printf("Invalid value.\n");
                break;
            }
            printf(delete_value(&head, value) ? "Deleted.\n" : "Value not found.\n");
        } else if (choice == 5) {
            int value;
            if (!read_int("Enter value to search: ", &value)) {
                printf("Invalid value.\n");
                break;
            }
            int position = search(head, value);
            if (position == -1) {
                printf("Value not found.\n");
            } else {
                printf("Value found at position %d.\n", position);
            }
        } else if (choice == 6) {
            printf("List: ");
            display(head);
        } else {
            printf("Unknown choice.\n");
        }
    }

    free_list(head);
    return 0;
}
