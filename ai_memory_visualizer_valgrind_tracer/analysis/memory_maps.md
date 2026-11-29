# Memory Maps Analysis: Stack, Heap, and Aliasing

## 1. Stack vs. Heap Memory & Object Lifetimes
- **Stack memory:** Holds activation frames for active function calls, including local variables, function parameters, and call return context. A stack object's lifetime starts when its frame/block is entered and ends when that frame is popped on return; reading or writing stack addresses from a popped frame accesses dead stack memory (undefined behavior).
- **Heap memory:** Allocated dynamically (`malloc`, `calloc`, `realloc`) and released explicitly (`free`). A heap block's lifetime is decoupled from call stack frames: it stays allocated until `free` is called with the exact base address returned by the allocator. Losing all pointers to a heap block without calling `free` leaks memory; accessing a block after `free` causes a use-after-free bug.

---

## 2. Step-by-Step Memory Maps Across Programs

### A. `stack_example.c` (Stack Frames & Lifetimes)
1. **Entry to `main`:** `main` stack frame is allocated with its local variables initialized/present for the lifetime of `main`.
2. **Function / recursive calls:** Each call pushes a new stack frame containing its own parameters and local variables. Each recursive call has a distinct frame instance with independent local storage.
3. **Frame exit / return:** When a called or recursive function returns, its stack frame is popped and its local variables end their lifetime. Any pointer still holding the stack address of a local variable from a returned frame points to a popped frame (dangling stack pointer).

### B. `heap_example.c` (Heap Allocation, Ownership & Deallocation)
1. **Before allocation:** Stack pointer variable(s) exist in the active stack frame; no heap object is owned yet.
2. **After `malloc`:** The allocator returns a heap base address `H_ADDR`; the stack pointer holds `H_ADDR`, and heap bytes `[H_ADDR .. H_ADDR + N - 1]` are live.
3. **At / after `free`:** The owning pointer must hold `H_ADDR` when `free(ptr)` is called. After `free(ptr)`, the heap block `[H_ADDR .. H_ADDR + N - 1]` is returned to the allocator, while `ptr` on the stack still holds the numeric address `H_ADDR` until reassigned or set to `NULL`.

### C. `aliasing_example.c` (Pointer Aliasing & Ownership)
1. **Initial allocation:** Stack pointer `p1` holds heap address `H_ADDR`.
2. **Aliasing (`p2 = p1`):** Stack pointer `p2` receives a copy of `H_ADDR`. Both `p1` and `p2` refer to the exact same heap object:
   - `Stack`: `p1 -> H_ADDR`, `p2 -> H_ADDR`
   - `Heap`: single allocated object at `H_ADDR`
3. **Mutation & reassignment:** Writing through `*p2` modifies the shared object read through `*p1`. Reassigning `p1` to another address or `NULL` leaves `p2` holding `H_ADDR`, so ownership tracking must account for `p2` before `free` or after `free`.

---

## 3. Documented AI Error & Manual Correction

### Incorrect / Misleading AI Claim
An AI-generated explanation claimed that:
1. Assigning `p2 = p1` allocates or copies a separate buffer for `p2`, and
2. Calling `free(p1)` automatically sets `p2` to `NULL` so `p2` can no longer reference freed memory.

### Why the AI Explanation Was Wrong
- `p2 = p1` copies the address value `H_ADDR` into `p2`; it does not create a separate heap allocation or copy the pointee data. Both pointers alias the same heap block.
- `free(p1)` passes the address value `H_ADDR` by value to the allocator and frees the heap block, without modifying `p2` (or `p1`) in the caller's stack frame. `p2` still holds `H_ADDR` as a dangling pointer, and dereferencing or freeing it again causes undefined behavior.

### Manual Correction
- Compiled with the provided `Makefile` and ran the binaries normally without Valgrind to verify runtime behavior.
- Separated stack pointer variables (`p1`, `p2`) from heap allocations (`H_ADDR`), explicitly tracking aliasing (`p1` and `p2` sharing `H_ADDR`) and exact lifetime endings at function returns and `free()` calls.
