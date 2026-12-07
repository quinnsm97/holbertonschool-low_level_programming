# Valgrind Analysis
This report outlines an analysis of the valgrind output when run on each of the example programs. This report was written with the consultation of chatGPT.

## Aliasing Example (`aliasing_example.c`)

### Valgrind command

`valgrind --leak-check=full --track-origins=yes ./aliasing_example`

### Runtime behavior

`make_numbers()` allocates a heap array of five integers and returns its address. In `main()`, both `a` and `b` store the same address, so they are aliases: `a[2]` and `b[2]` access the same integer.

The output confirms this because `a` and `b` have the same address, and both report the value `22` at index `2`.

### Reported valgrind errors

#### 1. Invalid read — `aliasing_example.c:42`

The program reads `b[2]` after calling `free(a)`.

Because `a` and `b` point to the same allocation, `free(a)` releases the heap block that `b` also points to. The pointer variable `b` still contains the old address, but the allocated array's lifetime has ended. Reading through `b` is therefore a **use-after-free** and an **invalid read**.

Valgrind reports that the accessed address is 8 bytes inside the 20-byte block that was freed at line 38. The block was originally allocated by `malloc()` in `make_numbers()` at line 12, called from `main()` at line 30.

#### 2. Invalid write — `aliasing_example.c:44`

The program writes to `b[3]` after the same allocation has been freed.

This is an **invalid write** caused by use-after-free. The write attempts to modify memory that no longer belongs to a live allocation. Valgrind reports the address as 12 bytes inside the freed 20-byte block.

#### 3. Invalid read — `aliasing_example.c:45`

The program reads `b[3]` after writing to it.

The preceding write did not make the freed allocation valid again. This read is another **use-after-free** and **invalid read**, reported at the same offset—12 bytes inside the freed block.

### Heap summary

- Total heap allocations: 2
- Total heap frees: 2
- Heap memory still in use at exit: 0 bytes
- Memory leaks: None reported
- Valgrind error summary: 3 errors from 3 contexts

The program frees the allocation, so Valgrind reports no leak. However, freeing the memory does not clear or update the other alias (`b`). The pointer remains dangling until it is no longer used or is explicitly set to `NULL`.

### AI explanation correction

- **Incorrect explanation:** AI was treating `b` as valid because it still contains the heap address, or implying that freeing `a` only affects `a`.
- **Correction:** `a` and `b` point to the same allocation. `free(a)` ends that allocation's lifetime, so `b` becomes a dangling pointer too.
- **Why it was wrong:** A pointer retaining an address does not mean the memory at that address is still allocated or safe to access.

## Crash Example (`crash_example.c`)

### What Valgrind reports

Valgrind reports an **invalid write of size 4** at `crash_example.c:32`. The write attempts to access address `0x0`, which is not a valid stack or heap address. The program then terminates with `SIGSEGV` (segmentation fault).

### Why it happens

The program requests `n = 0`. `allocate_numbers(0)` returns `NULL` without allocating memory. The code then attempts to write to `nums[0]`, but `nums` is `NULL`.

This is a **NULL pointer dereference**: the program tries to write an integer through a pointer that does not point to valid memory.

### Leak summary

Valgrind reports 1,024 bytes as **still reachable**, not definitely or indirectly lost. This means a pointer to that allocation was still available when the program exited, so Valgrind does not classify it as a confirmed memory leak. The crash prevents the program from completing normally, but the invalid write is the main error reported here.

## `heap_example.c`

### What Valgrind reports

Valgrind reports **6 bytes definitely lost** in one block. The allocation was made by `person_new()` at `heap_example.c:21`, called from `main()` at line 51.

The program performed 5 allocations and 4 frees, leaving 6 bytes allocated when it exited.

### Why it happens

Each person has a heap-allocated struct and a separately allocated name string. Bob’s struct and name are freed, and Alice’s struct is freed, but Alice’s name string is not.

Once Alice’s struct is freed, the program loses the pointer stored in `alice->name`. The name allocation is still allocated, but there is no longer a pointer available to free it.

### What “definitely lost” means

Valgrind can determine that the program has lost all pointers to this allocation. The 6 bytes are therefore a confirmed memory leak. The other leak categories are all zero.

## `stack_example.c`

### What Valgrind reports

Valgrind reports **0 errors** and no memory leaks. Its heap summary shows 1 allocation and 1 free, with 0 bytes in use at exit. All heap blocks were freed.

### What the output shows

The program recursively calls `walk_stack()` at depths 0 through 3. Each call has its own stack frame, with its own `local_int`, `local_buf`, and `marker` values.

The addresses for these local variables differ between recursive calls, showing that each call has its own local storage. As the recursive calls return, the `[exit]` output appears in reverse order: depth 3, then 2, then 1, then 0. Each frame prints the same local-variable addresses and values it printed when it entered.

`p_local` contains the address of that frame’s `local_int`. It points to a local variable in the current stack frame; it does not point to heap-allocated memory.

### Why there are no errors

The program uses its local variables while their stack frames are active and does not access them after those frames return. Valgrind detects no invalid reads or writes, and the program leaves no heap allocations outstanding.
