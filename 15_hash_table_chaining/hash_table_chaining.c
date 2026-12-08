#include <stdio.h>
#include <stdlib.h>

typedef struct HashNode {
    int key;
    struct HashNode *next;
} HashNode;

typedef struct HashTable {
    HashNode **buckets;  /* Array of chains; each chain is a linked list. */
    int size;            /* Number of buckets. */
} HashTable;

/* Required hash function. Normalize C's remainder so bucket index is valid. */
int hash_function(int key, int size) {
    int h = key % size;  /* The required key % size operation. */
    if (h < 0) {
        h += size;       /* Convert C remainder to a non-negative bucket. */
    }
    return h;
}

HashTable *hash_table_create(int size) {
    if (size <= 0) {
        return NULL;
    }

    HashTable *table = (HashTable *)malloc(sizeof(HashTable));
    if (table == NULL) {
        return NULL;
    }

    table->buckets = (HashNode **)calloc((size_t)size, sizeof(HashNode *));
    if (table->buckets == NULL) {
        free(table);
        return NULL;
    }

    table->size = size;
    return table;
}

/* Insert key at the head of its bucket's linked list. */
int hash_insert(HashTable *table, int key) {
    if (table == NULL || table->size <= 0) {
        return 0;
    }

    HashNode *node = (HashNode *)malloc(sizeof(HashNode));
    if (node == NULL) {
        return 0;
    }

    int index = hash_function(key, table->size);
    node->key = key;
    node->next = table->buckets[index];  /* Chain insertion at head. */
    table->buckets[index] = node;
    return 1;
}

/* Return 1 if key occurs anywhere in its bucket chain. */
int hash_search(const HashTable *table, int key) {
    if (table == NULL || table->size <= 0) {
        return 0;
    }

    int index = hash_function(key, table->size);
    const HashNode *current = table->buckets[index];

    while (current != NULL) {
        if (current->key == key) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

/* Delete the first matching key from its chain. Returns 1 if deleted. */
int hash_delete(HashTable *table, int key) {
    if (table == NULL || table->size <= 0) {
        return 0;
    }

    int index = hash_function(key, table->size);
    HashNode *current = table->buckets[index];
    HashNode *previous = NULL;

    while (current != NULL && current->key != key) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        return 0;  /* Key not found. */
    }

    if (previous == NULL) {
        table->buckets[index] = current->next;  /* Remove chain head. */
    } else {
        previous->next = current->next;
    }

    free(current);
    return 1;
}

void hash_display(const HashTable *table) {
    if (table == NULL) {
        printf("Hash table is not initialized.\n");
        return;
    }

    printf("\nHash table contents (bucket: keys):\n");
    for (int i = 0; i < table->size; i++) {
        printf("%d: ", i);
        const HashNode *current = table->buckets[i];
        if (current == NULL) {
            printf("(empty)");
        }
        while (current != NULL) {
            printf("%d", current->key);
            current = current->next;
            printf(current == NULL ? "" : " -> ");
        }
        printf("\n");
    }
}

void hash_table_destroy(HashTable *table) {
    if (table == NULL) {
        return;
    }

    for (int i = 0; i < table->size; i++) {
        HashNode *current = table->buckets[i];
        while (current != NULL) {
            HashNode *next = current->next;
            free(current);
            current = next;
        }
    }

    free(table->buckets);
    free(table);
}

int read_int(const char *prompt, int *value) {
    printf("%s", prompt);
    return scanf("%d", value) == 1;
}

int main(void) {
    int size;
    int choice;

    printf("Enter hash table size: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Enter a positive table size.\n");
        return 1;
    }

    HashTable *table = hash_table_create(size);
    if (table == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    while (1) {
        printf("\n--- Hash Table Using Chaining ---\n");
        printf("1. Insert key\n");
        printf("2. Delete key\n");
        printf("3. Search key\n");
        printf("4. Display table\n");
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
            printf(hash_insert(table, key) ? "Inserted.\n" : "Memory allocation failed.\n");
        } else if (choice == 2) {
            int key;
            if (!read_int("Enter key to delete: ", &key)) {
                printf("Invalid key.\n");
                break;
            }
            printf(hash_delete(table, key) ? "Deleted.\n" : "Key not found.\n");
        } else if (choice == 3) {
            int key;
            if (!read_int("Enter key to search: ", &key)) {
                printf("Invalid key.\n");
                break;
            }
            printf(hash_search(table, key) ? "Key found.\n" : "Key not found.\n");
        } else if (choice == 4) {
            hash_display(table);
        } else {
            printf("Unknown choice.\n");
        }
    }

    hash_table_destroy(table);
    return 0;
}
