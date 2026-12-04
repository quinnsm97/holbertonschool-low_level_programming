# Valgrind Analysis

## Aliasing Example (`aliasing_example.c`)

### Valgrind summary

- **Error type:** Use-after-free — 3 errors reported:
  - Invalid read at `main()` line 42 (`b[2]`).
  - Invalid write at `main()` line 44 (`b[3] = 1234`).
  - Invalid read at `main()` line 45 (`b[3]`).
- **Memory object:** The 20-byte heap allocation containing five integers.
- **Allocation:** `make_numbers()` at line 12, called from `main()` at line 30.
- **Deallocation:** `free(a)` at `main()` line 38.
- **Leak status:** No memory leak; Valgrind reports that all heap blocks were freed.

### What happened

1. `make_numbers(n)` allocates space for five integers and returns its address in `a`.
2. `b = a` copies that address into `b`. Both pointers refer to the same heap allocation; this is pointer aliasing.
3. Before the allocation is freed, `a[2]` and `b[2]` both contain `22`.
4. `free(a)` releases the allocation. It does not automatically set either pointer to `NULL`.
5. `b` still contains the old address, but the allocation's lifetime has ended. Therefore, `b` is a dangling pointer.
6. Reading `b[2]`, writing `b[3]`, and reading `b[3]` access freed memory, producing the three Valgrind errors.

### AI explanation correction

- **Incorrect explanation:** Because `b` is an alias of `a`, the allocation remains valid through `b` after `free(a)`.
- **Correction:** Aliasing means both pointers hold the same address; it does not give the allocation an additional lifetime. Freeing the allocation through `a` makes accesses through `b` invalid too. Neither pointer is automatically set to `NULL`.

### Key lesson

Freeing memory through one pointer invalidates every alias to that allocation. Set pointers to `NULL` after freeing when appropriate, but remember that setting `a = NULL` alone would not change `b`; `b` would still be dangling.