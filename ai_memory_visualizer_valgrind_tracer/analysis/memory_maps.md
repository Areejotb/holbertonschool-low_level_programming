# Memory Maps Analysis: Stack, Heap, and Aliasing

## 1. Stack vs. Heap Memory & Object Lifetimes
- **Stack memory:** Holds activation frames for active function calls (local variables, parameters, return context). A stack variable's lifetime begins on frame/block entry and ends when that frame is popped on return; dereferencing an address from a popped frame accesses dead stack memory (undefined behavior).
- **Heap memory:** Allocated dynamically (`malloc`, `calloc`, `realloc`) and released explicitly (`free`). A heap allocation's lifetime is independent of function call frames until `free` is called with the exact base address returned by the allocator. Losing all pointers to a heap block leaks memory; dereferencing after `free` causes a use-after-free bug.

## 2. Step-by-Step Memory Maps Across Programs
- **Stack (`stack_example.c`):** Each call/recursive invocation pushes a stack frame with its own locals; returning pops the frame and ends those locals' lifetimes.
- **Heap (`heap_example.c`):** `malloc` returns a heap address `H_ADDR` with live bytes `[H_ADDR .. H_ADDR + N - 1]`; `free(ptr)` releases that block while `ptr` on the stack still holds `H_ADDR` until set to `NULL`.
- **Aliasing (`aliasing_example.c`):** `p2 = p1` copies `H_ADDR` into `p2` so both `p1` and `p2` reference the same heap block; mutating via `*p2` affects `*p1`, and reassigning or freeing via one pointer leaves any alias holding `H_ADDR` unless updated.

## 3. Documented AI Error & Manual Correction
- **AI error:** Claimed `p2 = p1` creates a separate heap buffer and `free(p1)` automatically sets `p2` to `NULL`.
- **Why wrong & correction:** `p2 = p1` copies only the address value (`H_ADDR`), creating an alias to the same block, and `free(p1)` passes the address by value without modifying `p2` in the stack frame. Both pointers must be tracked as aliases and set to `NULL` after `free` to avoid dangling pointer dereferences or double-free errors.
