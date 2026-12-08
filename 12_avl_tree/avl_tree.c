#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left;
    struct Node *right;
    int height;  /* Height in nodes: leaf = 1, empty = 0. */
} Node;

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

int height(const Node *node) {
    return (node == NULL) ? 0 : node->height;
}

int balance_factor(const Node *node) {
    return (node == NULL) ? 0 : height(node->left) - height(node->right);
}

void update_height(Node *node) {
    if (node != NULL) {
        node->height = 1 + max_int(height(node->left), height(node->right));
    }
}

Node *create_node(int key) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        return NULL;
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

/* Right rotation for an LL imbalance. Increments total_rotations once. */
Node *rotate_right(Node *y, int *total_rotations) {
    Node *x = y->left;
    Node *T2 = x->right;

    x->right = y;
    y->left = T2;

    update_height(y);  /* y is lower after rotation; update it first. */
    update_height(x);

    if (total_rotations != NULL) {
        (*total_rotations)++;
    }
    return x;
}

/* Left rotation for an RR imbalance. Increments total_rotations once. */
Node *rotate_left(Node *x, int *total_rotations) {
    Node *y = x->right;
    Node *T2 = y->left;

    y->left = x;
    x->right = T2;

    update_height(x);
    update_height(y);

    if (total_rotations != NULL) {
        (*total_rotations)++;
    }
    return y;
}

/*
 * Insert key into an AVL tree.
 * After recursive insertion, restore heights and rebalance on return.
 * Prints which imbalance/rotation is required and performed at each rebalance.
 */
Node *insert_avl(Node *node, int key, int *total_rotations, int *allocation_failed) {
    if (node == NULL) {
        Node *new_node = create_node(key);
        if (new_node == NULL && allocation_failed != NULL) {
            *allocation_failed = 1;
        }
        return new_node;
    }

    if (key < node->key) {
        node->left = insert_avl(node->left, key, total_rotations, allocation_failed);
    } else if (key > node->key) {
        node->right = insert_avl(node->right, key, total_rotations, allocation_failed);
    } else {
        return node;  /* Duplicate key: no insertion and no rebalancing needed. */
    }

    update_height(node);
    int balance = balance_factor(node);

    /* LL: insertion went into left child's left subtree. */
    if (balance > 1 && key < node->left->key) {
        printf("  Rotation at node %d: LL; Right Rotation\n", node->key);
        return rotate_right(node, total_rotations);
    }

    /* LR: insertion went into left child's right subtree. */
    if (balance > 1 && key > node->left->key) {
        printf("  Rotation at node %d: LR; Left-Right Rotation\n", node->key);
        node->left = rotate_left(node->left, total_rotations);  /* First rotation. */
        return rotate_right(node, total_rotations);              /* Second rotation. */
    }

    /* RR: insertion went into right child's right subtree. */
    if (balance < -1 && key > node->right->key) {
        printf("  Rotation at node %d: RR; Left Rotation\n", node->key);
        return rotate_left(node, total_rotations);
    }

    /* RL: insertion went into right child's left subtree. */
    if (balance < -1 && key < node->right->key) {
        printf("  Rotation at node %d: RL; Right-Left Rotation\n", node->key);
        node->right = rotate_right(node->right, total_rotations); /* First rotation. */
        return rotate_left(node, total_rotations);                 /* Second rotation. */
    }

    return node;  /* No imbalance; tree remains AVL-balanced. */
}

int is_avl_balanced(const Node *node) {
    if (node == NULL) {
        return 1;
    }

    int balance = balance_factor(node);
    if (balance < -1 || balance > 1) {
        return 0;
    }
    return is_avl_balanced(node->left) && is_avl_balanced(node->right);
}

/* Find first unbalanced node, checking children first. */
Node *find_unbalanced(Node *node) {
    if (node == NULL) {
        return NULL;
    }

    Node *left_result = find_unbalanced(node->left);
    if (left_result != NULL) {
        return left_result;
    }
    Node *right_result = find_unbalanced(node->right);
    if (right_result != NULL) {
        return right_result;
    }

    int balance = balance_factor(node);
    return (balance < -1 || balance > 1) ? node : NULL;
}

const char *required_rotation(const Node *node) {
    if (node == NULL) {
        return "None";
    }

    int balance = balance_factor(node);
    if (balance > 1) {
        return (balance_factor(node->left) >= 0) ? "LL; Right Rotation"
                                                 : "LR; Left-Right Rotation";
    }
    if (balance < -1) {
        return (balance_factor(node->right) <= 0) ? "RR; Left Rotation"
                                                  : "RL; Right-Left Rotation";
    }
    return "None";
}

void inorder(const Node *node) {
    if (node == NULL) {
        return;
    }
    inorder(node->left);
    printf("%d ", node->key);
    inorder(node->right);
}

void free_tree(Node *node) {
    if (node == NULL) {
        return;
    }
    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

int main(void) {
    int n;
    Node *root = NULL;
    int total_rotations = 0;
    int allocation_failed = 0;

    printf("Enter number of insertions: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Enter a non-negative number.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        int key;
        printf("\nEnter key %d: ", i + 1);
        if (scanf("%d", &key) != 1) {
            printf("Invalid key.\n");
            free_tree(root);
            return 1;
        }

        printf("Inserting %d\n", key);

        int rotations_before = total_rotations;
        root = insert_avl(root, key, &total_rotations, &allocation_failed);

        if (allocation_failed) {
            printf("Memory allocation failed.\n");
            free_tree(root);
            return 1;
        }

        int balanced = is_avl_balanced(root);
        printf("AVL-balanced after insertion: %s\n", balanced ? "YES" : "NO");

        if (!balanced) {
            Node *unbalanced = find_unbalanced(root);
            if (unbalanced != NULL) {
                printf("Rotation required at node %d: %s\n",
                       unbalanced->key, required_rotation(unbalanced));
            }
        } else if (total_rotations == rotations_before) {
            printf("Rotation performed: none\n");
        } else {
            printf("Additional rotations performed this insertion: %d\n",
                   total_rotations - rotations_before);
        }
    }

    printf("\nTotal rotations required/performed: %d\n", total_rotations);
    printf("Inorder traversal: ");
    if (root == NULL) {
        printf("(empty)");
    } else {
        inorder(root);
    }
    printf("\n");

    free_tree(root);
    return 0;
}
