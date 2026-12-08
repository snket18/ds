# Data Structures Practicals in C

Second-year IT practicals implemented as **separate beginner-friendly C11 programs**, one folder per practical. Every implemented program includes comments, a `README.md` with explanation, sample input/output, complexity, compile instructions, and a tested sample where possible. No assignments are combined.

Repository: <https://github.com/snket18/ds>

## Complete assignment index

| Assignment | Folder | C program | Topic | Status |
|---|---|---|---|---|
| **1** | [`01_smallest_subarray/`](01_smallest_subarray/) | *Pending* | Find length of smallest subarray | **Needs exact condition** — no condition or screenshot was supplied; see folder README |
| **2** | [`02_bitonic_subarray/`](02_bitonic_subarray/) | [`bitonic_subarray.c`](02_bitonic_subarray/bitonic_subarray.c) | Longest bitonic subarray | Complete |
| **3A** | [`03a_modified_bubble_sort_even_indices/`](03a_modified_bubble_sort_even_indices/) | [`modified_bubble_sort_even_indices.c`](03a_modified_bubble_sort_even_indices/modified_bubble_sort_even_indices.c) | Modified bubble sort on even indices | Complete |
| **3B** | [`03b_insertion_sort_shifts_comparisons/`](03b_insertion_sort_shifts_comparisons/) | [`insertion_sort_shifts_comparisons.c`](03b_insertion_sort_shifts_comparisons/insertion_sort_shifts_comparisons.c) | Insertion sort; count shifts and comparisons | Complete |
| **4A** | [`04a_merge_sort/`](04a_merge_sort/) | [`merge_sort.c`](04a_merge_sort/merge_sort.c) | Merge sort | Complete |
| **4B** | [`04b_selection_sort_final_indices/`](04b_selection_sort_final_indices/) | [`selection_sort_final_indices.c`](04b_selection_sort_final_indices/selection_sort_final_indices.c) | Selection sort; returned final indices | Complete |
| **5A** | [`05a_quick_sort_middle_pivot/`](05a_quick_sort_middle_pivot/) | [`quick_sort_middle_pivot.c`](05a_quick_sort_middle_pivot/quick_sort_middle_pivot.c) | Quick sort; middle-element pivot | Complete |
| **5B** | [`05b_heap_sort_first_k/`](05b_heap_sort_first_k/) | [`heap_sort_first_k.c`](05b_heap_sort_first_k/heap_sort_first_k.c) | Heap sort; display first K | Complete |
| **6** | [`06_linked_list/`](06_linked_list/) | [`linked_list.c`](06_linked_list/linked_list.c) | Singly linked list | Complete |
| **7A** | [`07a_stack_array_balanced_parentheses/`](07a_stack_array_balanced_parentheses/) | [`stack_array_balanced_parentheses.c`](07a_stack_array_balanced_parentheses/stack_array_balanced_parentheses.c) | Array stack; balanced `()`, `{}`, `[]` | Complete |
| **7B** | [`07b_stack_linked_list/`](07b_stack_linked_list/) | [`stack_linked_list.c`](07b_stack_linked_list/stack_linked_list.c) | Stack using linked list | Complete |
| **8** | [`08_queue_array_reverse_first_k/`](08_queue_array_reverse_first_k/) | [`queue_array_reverse_first_k.c`](08_queue_array_reverse_first_k/queue_array_reverse_first_k.c) | Array queue; reverse first K in-place | Complete |
| **9** | [`09_circular_queue_rotate_right/`](09_circular_queue_rotate_right/) | [`circular_queue_rotate_right.c`](09_circular_queue_rotate_right/circular_queue_rotate_right.c) | Circular queue; rotate right K | Complete |
| **11** | [`11_binary_search_tree/`](11_binary_search_tree/) | [`binary_search_tree.c`](11_binary_search_tree/binary_search_tree.c) | Binary search tree using linked nodes | Complete |
| **12** | [`12_avl_tree/`](12_avl_tree/) | [`avl_tree.c`](12_avl_tree/avl_tree.c) | AVL insertion; balance, rotations, totals | Complete |
| **13** | [`13_graph_adjacency_matrix_list/`](13_graph_adjacency_matrix_list/) | [`graph_adjacency_matrix_list.c`](13_graph_adjacency_matrix_list/graph_adjacency_matrix_list.c) | Undirected graph; adjacency matrix + list | Complete |
| **14** | [`14_bfs_dfs/`](14_bfs_dfs/) | [`bfs_dfs.c`](14_bfs_dfs/bfs_dfs.c) | BFS + DFS; order, visited, queue/stack | Complete |
| **15** | [`15_hash_table_chaining/`](15_hash_table_chaining/) | [`hash_table_chaining.c`](15_hash_table_chaining/hash_table_chaining.c) | Chaining hash table; insert/delete/search; `key % size` | Complete |

There is no Question 10 in the supplied assignment list. Question 1 is intentionally marked pending rather than silently skipped or given a guessed condition. Questions 3A/3B, 4A/4B, 5A/5B, 7A/7B are separate programs, not combined.

## Build any implemented program

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic program.c -o program
./program
```

Replace `program.c` with the C file in an assignment folder. Input formats and sample sessions are documented in each folder's `README.md`. Programs read from standard input and write to standard output. No non-standard C libraries are required.

## Testing status

All implemented programs in this repository are checked for:

1. Successful compilation with C11.
2. Strict warnings: `-Wall -Wextra -Wpedantic`.
3. Execution against documented sample input.
4. Core edge cases such as empty/single-element inputs, duplicates, invalid K, rotations, balancing cases, and unsuccessful searches/deletions where relevant.
5. Memory cleanup for dynamically allocated structures.

Only Question 1 remains unimplemented because its problem condition is incomplete. **No screenshot or alternate condition was provided after it was requested.** Please provide the missing statement so a separate `01_smallest_subarray/smallest_subarray.c`, tests, and documentation can be added.

## Requirements checklist

- [x] Separate C program for every complete assignment; no complete assignment omitted or merged.
- [x] Separate folder for each practical.
- [x] Simple, clean, beginner-friendly code and comments.
- [x] Compilation and runtime testing.
- [x] Sample input and output in each completed folder.
- [x] `README.md` in each assignment folder with explanation and time complexity.
- [x] Complete assignment index.
- [x] Question 1 clarification requested rather than guessing.
- [ ] Question 1 pending exact condition/screenshot.
