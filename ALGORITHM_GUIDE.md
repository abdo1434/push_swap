# Push_swap — Algorithm Guide

This document explains the algorithm-related work in this Push_swap project. It is written for teammates who will integrate and implement the stack operations.

> **Important:** This guide describes the source files in the uploaded project archive. It does not claim that the whole project is finished. The operation functions (`sa`, `pb`, `ra`, etc.) must be implemented and tested by the team. A few algorithm files also have integration tasks listed at the end.

## 1. Project structure

```text
push_swap/
├── algorithms/
│   ├── simple.c
│   ├── medium.c
│   ├── push_chunks.c
│   ├── push_back_to_a.c
│   ├── bring_top.c
│   ├── bring_max_index_to_top.c
│   ├── complex.c
│   ├── adaptive.c
│   ├── disorder.c
│   └── push_swap.h
├── indexing/
│   ├── init_index.c
│   └── assign_index.c
└── parsing/
    └── ...
```

The algorithm code assumes that the stack is a singly linked list and that each node has:

```c
typedef struct s_stack
{
    int             data;
    int             index;
    struct s_stack  *next;
}   t_stack;
```

- `data`: the original integer supplied to the program.
- `index`: the normalized rank of the value, from `0` (smallest) to `size - 1` (largest).
- `next`: pointer to the next node.

## 2. Why do we use indexes?

Sorting by indexes makes the algorithms independent of the actual input values. For example:

```text
Original values:  40  10  30  20
Indexes:           3   0   2   1
```

The smallest value receives index `0`, the next smallest receives `1`, and so on. This is also called **coordinate compression** or rank assignment.

### `init_index.c` — `init_index`

```c
void init_index(t_stack *stack);
```

Walks through the linked list and sets every node's index to `-1`. This marks every node as not indexed yet.

### `assign_index.c` — `assign_index`

```c
void assign_index(t_stack *stack);
```

For each rank from `0` to `size - 1`, it scans the list and finds the smallest node whose index is still `-1`. It assigns the current rank to that node.

This implementation repeatedly scans the list, so its time complexity is **O(n²)**. It assumes that the input contains no duplicates; duplicate validation belongs to parsing.

## 3. Simple algorithm — selection-style sorting

File: `algorithms/simple.c`

The simple algorithm repeatedly finds the largest value in Stack A, moves it to the top, and pushes it to Stack B. Once A is empty, it pushes everything back from B to A.

### Functions

- `stack_size`: counts the nodes in a stack.
- `find_min_position`: returns the zero-based position of the smallest `data` value.
- `find_max_position`: returns the zero-based position of the largest `data` value.
- `simple_sort`: repeatedly calls `bring_max_to_top`, then `pb`; after A is empty, it calls `pa` until B is empty.

### Example

```text
Initial A:  3  1  4  2       B: empty

Move max 4 to top, then pb:
A:          3  1  2          B: 4

Move max 3 to top, then pb:
A:          1  2             B: 3  4

Move max 2 to top, then pb:
A:          1                B: 2  3  4

Move max 1 to top, then pb:
A: empty                     B: 1  2  3  4

Push everything back with pa:
A:          1  2  3  4       B: empty
```

The algorithm is easy to understand but is not efficient for large inputs. Its repeated searches and rotations can lead to quadratic-scale work.

## 4. Helpers for moving an element to the top

File: `algorithms/bring_top.c`

### `bring_min_to_top`

Finds the position of the smallest value in A. If it is in the first half, it uses `ra`; otherwise, it uses `rra`. It chooses the direction requiring fewer rotations.

### `bring_max_to_top`

Does the same thing for the largest value in A.

The position functions return zero-based positions. The helper compares the position with `size / 2` to choose the rotation direction.

File: `algorithms/bring_max_index_to_top.c`

### `bring_max_index_to_top`

Finds the position of the largest index in B using `find_max_index_position`. It uses `rb` when the node is in the first half, or `rrb` when it is in the second half. The goal is to bring the largest remaining rank to the top of B before `pa`.

File: `algorithms/medium.c`

### `find_max_index_position`

Scans a stack and returns the zero-based position of the node with the greatest index. It returns `-1` if the stack is empty.

## 5. Medium algorithm — chunk sort

Files:

- `algorithms/medium.c`
- `algorithms/push_chunks.c`
- `algorithms/push_back_to_a.c`

The medium algorithm uses indexes and divides the index range into chunks. Instead of moving values to B in completely random rank order, it pushes a group of nearby ranks at a time.

### `medium_sort`

The current implementation:

1. Gets the initial size of A.
2. Calls `init_index` and `assign_index` to rank all values.
3. Chooses a chunk size:
   - For up to 100 elements: `size / 5`.
   - For more than 100 elements: `35`.
   - If the result is smaller than 1, it uses `1`.
4. Calls `push_chunks` to move all elements from A to B.
5. Calls `push_back_to_a` to rebuild A in ascending order.

### `push_chunks`

The function uses `pushed` to track how many elements have already been moved to B.

For each element at the top of A:

- If `index <= pushed`, it calls `pb`, then `rb`. This pushes the element to B and rotates B, placing it deeper in the stack.
- Else if `index <= pushed + chunk_size`, it calls `pb` without rotating B.
- Otherwise, it calls `ra` to inspect another element in A.

This continues until the original number of elements has been pushed.

### `push_back_to_a`

While B is not empty:

1. `bring_max_index_to_top` moves the largest remaining index in B to its top.
2. `pa` pushes that node to A.

Pushing ranks from largest to smallest onto the top of A results in A being ordered from smallest to largest when the process finishes.

## 6. Complex algorithm — binary LSD Radix Sort

File: `algorithms/complex.c`

The current complex algorithm is a binary **LSD (Least Significant Bit first) Radix Sort**. It sorts the normalized indexes, not the original integer values.

### `get_max_bits`

This is a `static` helper, so it is private to `complex.c`.

It calculates how many binary digits are needed to represent the largest index (`size - 1`). Examples:

| Number of elements | Largest index | Number of bits |
|---:|---:|---:|
| 2 | 1 | 1 |
| 4 | 3 | 2 |
| 8 | 7 | 3 |
| 100 | 99 | 7 |
| 500 | 499 | 9 |

### `radix_sort`

For each bit position, starting from bit `0`:

- Read the index of the node at the top of A.
- If that bit is `0`, call `pb` to move the node to B.
- If that bit is `1`, call `ra` to keep the node in A and move it to the bottom.
- After processing the original number of elements, call `pa` until B is empty.
- Move to the next bit position.

The loop runs once for every bit needed to represent the largest index. Because each pass preserves the relative order of elements within the `0` and `1` groups, processing bits from least significant to most significant produces sorted indexes.

### Small example

Indexes:

```text
A: 3 0 2 1

Binary:
3 = 11
0 = 00
2 = 10
1 = 01
```

For bit `0`, the first bit inspected from the right:

- `3` has bit `1` → `ra`.
- `0` has bit `0` → `pb`.
- `2` has bit `0` → `pb`.
- `1` has bit `1` → `ra`.

Then all elements in B are returned to A with `pa`. The next pass checks bit `1`. After all bit positions have been processed, A is sorted by index.

### Important integration fix

In the uploaded `complex.c`, `radix_sort` calculates `size` and `max_bits`, but it does **not** call `init_index` or `assign_index`. Therefore, it currently assumes that indexes have already been assigned before it is called.

The caller must guarantee this, or the team should add indexing inside `radix_sort` (or in a common algorithm-selection layer). Do not initialize indexes after they have already been assigned, because that would reset them to `-1`.

## 7. Operation functions required by the algorithms

The algorithm files call operations but do not implement them. The team responsible for operations should provide the correct functions and prototypes, including the operations used here:

| Operation | Expected effect |
|---|---|
| `pa` | Push the top node of B onto A |
| `pb` | Push the top node of A onto B |
| `ra` | Rotate A upwards: first node becomes last |
| `rra` | Reverse rotate A: last node becomes first |
| `rb` | Rotate B upwards: first node becomes last |
| `rrb` | Reverse rotate B: last node becomes first |

These operations must safely handle empty stacks and stacks with one node. They must update the stack-head pointers correctly. They should print the exact operation name and newline to standard output when an operation is actually performed, according to the project requirements.

## 8. Current status and remaining work

Based on the uploaded archive:

- `simple.c`, `medium.c`, the chunk helpers, indexing files, and `complex.c` contain algorithm code.
- `adaptive.c` and `disorder.c` are empty in this snapshot; no adaptive algorithm or disorder calculation is implemented there yet.
- `complex.c` needs an indexing guarantee as described above.
- The algorithm header contains repeated declarations (for example, `simple_sort` and `find_min_position`) and a declaration for `push_back_all` that is not implemented in the algorithm files shown. Clean up declarations and ensure every declared function has a matching implementation where required.
- Several functions assume non-NULL stack pointers. Add appropriate guards where the caller does not already guarantee valid, non-empty stacks.
- The uploaded archive does not include the operation implementation files, so a full link, runtime test, or operation-count benchmark cannot be confirmed from this snapshot.

## 9. Suggested team integration checklist

- [ ] Implement and test each stack operation independently.
- [ ] Add operation prototypes to the shared header exactly once.
- [ ] Confirm all algorithm files include the same shared header.
- [ ] Decide where indexing is performed so every algorithm receives valid indexes when needed.
- [ ] Connect the chosen algorithm to the program's main/dispatcher.
- [ ] Check empty, one-element, two-element, already-sorted, reverse-sorted, negative, and mixed-value inputs.
- [ ] Run the required compiler flags and Norminette on all source files.
- [ ] Test with the Push_swap checker and verify that the final stack is sorted.
- [ ] Measure operation counts on representative 100-element and 500-element inputs.

## 10. Summary

This project currently contains three sorting approaches:

1. **Simple:** repeatedly extracts the maximum from A, stores it in B, then pushes all values back.
2. **Medium:** assigns ranks, pushes elements in chunks, then brings the maximum remaining rank in B to the top before pushing it back to A.
3. **Complex:** uses binary LSD Radix Sort on the assigned ranks, processing one bit per pass with `pb`, `ra`, and `pa`.

The operation implementation and integration are separate team tasks. Once those are complete, the algorithms must be compiled and tested together; source-level presence alone does not prove that the complete Push_swap project works.
