#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left;
    struct Node *right;
} Node;

Node *create_node(int key) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        return NULL;
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* Insert key in BST order. Duplicate keys are ignored. */
Node *insert(Node *root, int key, int *allocation_failed) {
    if (root == NULL) {
        Node *node = create_node(key);
        if (node == NULL && allocation_failed != NULL) {
            *allocation_failed = 1;
        }
        return node;
    }

    if (key < root->key) {
        root->left = insert(root->left, key, allocation_failed);
    } else if (key > root->key) {
        root->right = insert(root->right, key, allocation_failed);
    }
    return root;
}

Node *search(Node *root, int key) {
    while (root != NULL) {
        if (key == root->key) {
            return root;
        }
        root = (key < root->key) ? root->left : root->right;
    }
    return NULL;
}

Node *find_minimum(Node *root) {
    if (root == NULL) {
        return NULL;
    }
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

/* Delete the first node with matching key; BST keys are unique here. */
Node *delete_node(Node *root, int key) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->key) {
        root->left = delete_node(root->left, key);
    } else if (key > root->key) {
        root->right = delete_node(root->right, key);
    } else {
        /* Node has zero or one child. */
        if (root->left == NULL) {
            Node *replacement = root->right;
            free(root);
            return replacement;
        }
        if (root->right == NULL) {
            Node *replacement = root->left;
            free(root);
            return replacement;
        }

        /* Node has two children: replace key with inorder successor. */
        Node *successor = find_minimum(root->right);
        root->key = successor->key;
        root->right = delete_node(root->right, successor->key);
    }
    return root;
}

void inorder(const Node *root) {
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

void preorder(const Node *root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->key);
    preorder(root->left);
    preorder(root->right);
}

void postorder(const Node *root) {
    if (root == NULL) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->key);
}

void print_traversal(const char *name, const Node *root, void (*traverse)(const Node *)) {
    printf("%s: ", name);
    if (root == NULL) {
        printf("(empty)");
    } else {
        traverse(root);
    }
    printf("\n");
}

void free_tree(Node *root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int read_int(const char *prompt, int *value) {
    printf("%s", prompt);
    return scanf("%d", value) == 1;
}

int main(void) {
    Node *root = NULL;
    int choice;
    int allocation_failed = 0;

    while (1) {
        printf("\n--- Binary Search Tree (Linked List) ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Search\n");
        printf("4. Inorder\n");
        printf("5. Preorder\n");
        printf("6. Postorder\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            int key;
            if (!read_int("Enter key: ", &key)) {
                printf("Invalid key.\n");
                break;
            }
            int already_present = search(root, key) != NULL;
            Node *new_root = insert(root, key, &allocation_failed);
            if (new_root == NULL && root == NULL) {
                printf("Memory allocation failed.\n");
                break;
            }
            root = new_root;
            if (allocation_failed) {
                printf("Memory allocation failed.\n");
                allocation_failed = 0;
            } else if (already_present) {
                printf("Key already exists; duplicates are ignored.\n");
            } else {
                printf("Inserted.\n");
            }
        } else if (choice == 2) {
            int key;
            if (!read_int("Enter key to delete: ", &key)) {
                printf("Invalid key.\n");
                break;
            }
            if (search(root, key) == NULL) {
                printf("Key not found.\n");
            } else {
                root = delete_node(root, key);
                printf("Deleted.\n");
            }
        } else if (choice == 3) {
            int key;
            if (!read_int("Enter key to search: ", &key)) {
                printf("Invalid key.\n");
                break;
            }
            printf(search(root, key) != NULL ? "Key found.\n" : "Key not found.\n");
        } else if (choice == 4) {
            print_traversal("Inorder", root, inorder);
        } else if (choice == 5) {
            print_traversal("Preorder", root, preorder);
        } else if (choice == 6) {
            print_traversal("Postorder", root, postorder);
        } else {
            printf("Unknown choice.\n");
        }
    }

    free_tree(root);
    return 0;
}
