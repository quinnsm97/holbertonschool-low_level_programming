# Memory Maps
These memory maps outline the following topics for each of the example programs:
- Stack frames and local variables
- Heap allocations
- Pointer values and aliases
- Object lifetimes
This report was written with the consultation of chatGPT.

## 1. Aliasing Example (`aliasing_example.c`)

### Step 1: Enter `main()`
**Stack frame — `main()`**
- `a`: `int *`, initialized to `NULL`
- `b`: `int *`, initialized to `NULL`
- `n`: `int`, value `5`

No heap allocation exists yet.

### Step 2: Call `make_numbers(n)`
A new stack frame is created for `make_numbers()`.

**Stack frame — `make_numbers()`**
- `n`: parameter, value `5`
- `i`: loop counter
- `arr`: `int *`, initialized to `NULL`

### Step 3: Allocate and populate the array
`malloc(sizeof(int) * n)` allocates space for five integers on the heap. 

The array is populated with:

| Index | Value |
|---|---:|
| `arr[0]` | 0 |
| `arr[1]` | 11 |
| `arr[2]` | 22 |
| `arr[3]` | 33 |
| `arr[4]` | 44 |

### Step 4: Return to `main()`
`make_numbers()` returns the heap address stored in `arr`.

Its stack frame disappears, so its local variables `n`, `i`, and `arr` cease to exist. The heap allocation remains.

**Stack — `main()`**
- `a`: points to the heap array
- `b`: `NULL`
- `n`: `5`

### Step 5: Create an alias
The statement `b = a` copies the address stored in `a` into `b`. It does not create another allocation.

```text
STACK                         HEAP
a ─────────┐
            ├───────────────> [0][11][22][33][44]
b ─────────┘
n = 5
```
Both `a` and `b` point to the same heap allocation. This is pointer aliasing.

### Step 6: Free the allocation

`free(a)` releases the heap allocation.

- The heap array's lifetime ends.
- `a` and `b` still contain the old address.
- Both pointers are dangling.
- The pointer variables themselves still exist in `main()`'s stack frame.

### Step 7: Object lifetimes

| Object | Lifetime |
|---|---|
| `main()` local variables `a`, `b`, and `n` | Until `main()` returns |
| `make_numbers()` local variables `n`, `i`, and `arr` | Until `make_numbers()` returns |
| Heap array | From successful `malloc()` until `free(a)` |

The caller (main) is responsible for freeing the heap allocation returned by `make_numbers()`.

## 2. Crash Example (`crash_example.c`)

### Step 1: Enter `main()`

`main()` creates two local variables:

- `nums`: initialized to `NULL`
- `n`: initialized to `0`

```text
STACK — main()
- nums: NULL
- n: 0

HEAP
- No allocation yet
```

### Step 2: Call `allocate_numbers(n)`

`main()` passes the value `0` to `allocate_numbers()`. A new stack frame is created.

```text
STACK — allocate_numbers()
- n: 0
- arr: NULL
- i: 0

STACK — main()
- nums: NULL
- n: 0

HEAP
- No allocation
```

### Step 3: Return `NULL`

The condition `n <= 0` is true, so `allocate_numbers()` returns `NULL` before calling `malloc()`. Its stack frame disappears, and `main()` assigns the returned `NULL` to `nums`.

```text
STACK — main()
- nums: NULL
- n: 0

HEAP
- No allocation
```

### Step 4: Invalid write

The statement `nums[0] = 42` attempts to write through a `NULL` pointer.

- `nums` does not point to an allocated array.
- The write is invalid and causes a segmentation fault.
- The program crashes before reaching `printf()` or `free(nums)`.

### Object lifetimes

| Object | Lifetime |
|---|---|
| `main()` local variables `nums` and `n` | Until `main()` exits; the program crashes before a normal return |
| `allocate_numbers()` local variables `n`, `arr`, and `i` | Until `allocate_numbers()` returns |
| Heap allocation | None; `malloc()` is never reached |

This example demonstrates a **NULL pointer dereference**, specifically an invalid write.

## 3. Heap Example (`heap_example.c`)

### Step 1: Enter `main()`

`main()` creates two local pointer variables, `alice` and `bob`, and initializes both to `NULL`.

**Stack — `main()`**
- `alice`: `NULL`
- `bob`: `NULL`

**Heap**
- No allocations yet.

### Step 2: Create Alice

`person_new("Alice", 30)` allocates:
1. A `Person` struct on the heap.
2. A separate character array for `"Alice"` on the heap.

The function’s local variables (`i`, `len`, and `p`) exist in its stack frame while it runs. It copies the name into the allocated array, stores `30` in `p->age`, and returns the struct’s address.

After the function returns, its stack frame disappears. `alice` in `main()` receives the returned address.

**Stack — `main()`**
- `alice`: points to Alice’s `Person` struct
- `bob`: `NULL`

**Heap**
- Alice’s `Person`: `name` points to the `"Alice"` character array; `age` is `30`.
- Alice’s name array: contains `"Alice\0"`.

### Step 3: Create Bob

`person_new("Bob", 41)` similarly allocates a `Person` struct and a separate character array for `"Bob"`.

**Stack — `main()`**
- `alice`: points to Alice’s `Person` struct
- `bob`: points to Bob’s `Person` struct

**Heap**
- Alice’s `Person` and name array remain allocated.
- Bob’s `Person`: `name` points to the `"Bob"` character array; `age` is `41`.
- Bob’s name array: contains `"Bob\0"`.

### Step 4: Print the objects

The `printf` calls read each struct’s address, name pointer, and age. No memory is allocated or freed.

### Step 5: Free Bob

`free(bob->name)` releases Bob’s name array.

`free(bob)` releases Bob’s `Person` struct.

After these calls, `bob` still contains the old address, but the struct and name array it referred to no longer exist. The program does not use `bob` again.

### Step 6: Partially free Alice

`person_free_partial(alice)` calls `free(p)`, which releases Alice’s `Person` struct.

It does **not** free `alice->name` first. Alice’s name array remains allocated, but its pointer was stored inside the now-freed struct. The program has lost the pointer to that allocation, so the name array is leaked.

### Object lifetimes

| Object | Lifetime |
|---|---|
| `alice` and `bob` pointer variables | Until `main()` returns |
| Local variables in `person_new()` | Until each `person_new()` call returns |
| Alice’s `Person` struct | From its successful `malloc()` until `person_free_partial(alice)` |
| Alice’s name array | From its successful `malloc()`; **not freed by this program** |
| Bob’s `Person` struct | From its successful `malloc()` until `free(bob)` |
| Bob’s name array | From its successful `malloc()` until `free(bob->name)` |

**Key point:** Bob’s struct and name are both freed. Alice’s struct is freed, but Alice’s separately allocated name array is leaked.

### AI Errors and Corrections

- **Incorrect explanation:** The AI described `name` as pointing to an empty allocation when discussing the `printf` output.
- **Correction:** `person_new()` copies the characters into the allocated name buffer and adds `'\0'`. The `%p` format prints the buffer's address; `%s` prints the string stored there.
- **Why it was wrong:** The output showed the pointer address, not the contents of the allocated buffer.

## 4. Stack Example (`stack_example.c`)

### Step 1: Enter `main()`

`main()` prints a message and calls `walk_stack(0, 3)`.

**Stack — `main()`**
- `main()` is active.

### Step 2: Enter `walk_stack(0, 3)`

A new `walk_stack()` frame is created.

**Local variables**
- `depth`: `0`
- `max_depth`: `3`
- `marker`: `0`

It calls `dump_frame("enter", 0)`.

### Step 3: Enter `dump_frame("enter", 0)`

A `dump_frame()` frame is created.

**Local variables**
- `label`: points to the string literal `"enter"`
- `depth`: `0`
- `local_int`: `100`
- `local_buf`: contains `"A"`
- `p_local`: points to `local_int`

`dump_frame()` prints the label, depth, addresses, and values. When it returns, its stack frame and local variables cease to exist.

### Step 4: Recurse through `walk_stack()`

Because `depth < max_depth`, `walk_stack()` calls itself with `depth + 1`.

Each recursive call creates a separate stack frame with its own `depth`, `max_depth`, and `marker`.

| `depth` | `marker` | `local_int` in `dump_frame()` | `local_buf` |
|---:|---:|---:|---|
| 0 | 0 | 100 | `"A"` |
| 1 | 10 | 101 | `"B"` |
| 2 | 20 | 102 | `"C"` |
| 3 | 30 | 103 | `"D"` |

Each `dump_frame()` call has its own `local_int`, `local_buf`, and `p_local`. Each `p_local` points to the `local_int` in that specific `dump_frame()` frame.

### Step 5: Reach the deepest call

At `depth == 3`, the condition `depth < max_depth` is false, so `walk_stack()` does not recurse further.

It calls `dump_frame("exit", 3)`, then returns. The `walk_stack()` frame for depth 3 is removed.

### Step 6: Unwind the recursive calls

As each `walk_stack()` call returns, its frame is removed. The previous call resumes and runs its `"exit"` `dump_frame()` call.

The calls exit in reverse order: depth `3`, `2`, `1`, then `0`.

Each `marker` remains in its own `walk_stack()` frame until that call returns. The printed marker address is the address of that frame’s local variable.

### Object lifetimes

| Object | Lifetime |
|---|---|
| `main()` local state | Until `main()` returns |
| Each `walk_stack()` frame and its locals | From that recursive call’s entry until it returns |
| Each `dump_frame()` frame and its locals | From that `dump_frame()` call’s entry until it returns |
| `p_local` | Exists only during its `dump_frame()` call; points to that call’s `local_int` |
| String literals `"enter"` and `"exit"` | For the duration of the program |

**Key point:** Recursive calls have separate stack frames and separate local variables, even though they execute the same function. When a function returns, its local variables cease to exist; pointers to those locals must not be used afterward.