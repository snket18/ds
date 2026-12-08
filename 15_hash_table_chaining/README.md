# Question 15 — Hash Table Using Chaining with Linked Lists

## Explanation

This menu-driven program implements a hash table for integers. `size` separate buckets are stored in an array. Each bucket holds a **singly linked list** (a chain), so multiple keys that map to the same bucket can coexist.

### Required hash function

```c
hash(key) = key % size
```

The code first evaluates C's `key % size`. For non-negative keys this is exactly `key % size`. If a negative key is supplied, C can produce a negative remainder; `size` is added to normalize it to a valid bucket in `0..size-1`, while still implementing `key % size` followed by bucket-index normalization. The original key value in each node is unchanged.

### Operations

- **Insertion:** compute `bucket = key % size` (with non-negative-bucket normalization), allocate a node, set `node->key`, and insert it at the **head** of `bucket`. Duplicate keys are permitted unless the caller checks `hash_search` first; insertion itself does not reject duplicates.
- **Deletion:** compute the same bucket, scan its chain with `current` and `previous`, unlink and `free` the first matching node. Report key not found if scanning reaches `NULL`.
  - Head match: set `buckets[bucket]` to `current->next`.
  - Later match: set `previous->next` to `current->next`.
- **Searching:** compute the same bucket and scan only that chain until matching key or `NULL`; return found/not found.
- **Display:** print each bucket number, `(empty)`, or keys in current chain order.
- **0:** exit; every allocated node and all bucket memory are freed.

## Sample session

```text
7
1
15
1
5
1
8
1
10
1
1
4
2
8
3
5
4
0
```

Input explanation: table size `7`; insert `15`, `5`, `8`, `10`, `1`; display; delete `8`; search `5`; display; exit.

### Sample output for display operations

```text
Hash table contents (bucket: keys):
0: (empty)
1: 1 -> 8 -> 15
2: (empty)
3: 10
4: (empty)
5: 5
6: (empty)

Key found.
...
Hash table contents (bucket: keys):
0: (empty)
1: 1 -> 15
2: (empty)
3: 10
4: (empty)
5: 5
6: (empty)
```

Because insertion is at chain head, equal-bucket keys print in reverse insertion order among keys sharing that bucket. `15`, `8`, and `1` all use bucket `1`. Deleting `8` leaves `1 -> 15`. Repeated menu prompts are omitted in this excerpt.

## Time complexity

Let `n` be number of stored keys, `m` be table size, and `α = n / m` be load factor.

| Operation | Average case | Worst case | Extra space per operation |
|---|---:|---:|---:|
| Insertion at chain head | `O(1)` | `O(1)` | `O(1)` |
| Search | `O(1 + α)` | `O(n)` all keys in one chain | `O(1)` |
| Deletion | `O(1 + α)` | `O(n)` all keys in one chain | `O(1)` |
| Display all | `O(m + n)` | `O(m + n)` | `O(1)` |
| Destroy all | `O(m + n)` | `O(m + n)` | `O(1)` |

- **Storage space:** `O(m + n)`.
- **Hash computation itself:** `O(1)` for integer keys.
- Average `O(1 + α)` search/deletion assumes keys distribute reasonably across buckets; every key can share one chain in worst case.
- Chaining avoids overflow while buckets remain available; table resizing/rehashing is not included.

## Compile and run

```sh
gcc -std=c11 -Wall -Wextra hash_table_chaining.c -o hash_table_chaining
./hash_table_chaining
```
