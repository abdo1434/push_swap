# push_swap

A 42 School `push_swap` implementation using linked-list stacks.

## Algorithms

- `--simple`: repeatedly moves the current maximum from A to B, then pushes all values back.
- `--medium`: assigns normalized indexes, pushes values in chunks, then restores them in descending-index order from B.
- `--complex` (default): binary LSD Radix Sort over normalized indexes.
- `--adaptive`: simple for up to 5 values, chunk sort up to 100 values, and Radix Sort above 100.

## Build

The operations team must provide these files in `operations/`:

`sa.c`, `sb.c`, `ss.c`, `pa.c`, `pb.c`, `ra.c`, `rb.c`, `rr.c`, `rra.c`, `rrb.c`, `rrr.c`.

Each operation must update the linked-list stacks and write its exact operation name followed by `\n` to standard output. The project cannot link until these implementations are present.

Then run:

```sh
make
./push_swap --complex 4 67 3 1 0
```

Valid flags: `--simple`, `--medium`, `--complex`, `--adaptive`, and `--bench`. `--bench` is parsed and reserved; benchmark reporting is not implemented in this version.

With no algorithm flag, `--complex` is used. Invalid input and duplicates print `Error` to standard error.
