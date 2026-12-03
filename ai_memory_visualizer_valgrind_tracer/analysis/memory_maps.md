# Task 0 — AI Memory Visualizer

## Build and execution

The examples were built with the supplied `Makefile` on x86-64 Linux with GCC 14.2.0 and run normally without Valgrind. `make stack_example heap_example` used the original flags. For `aliasing_example`, GCC reported four uses of `b` after `free(a)`, and `-Werror` stopped the build. The target was rebuilt with `make aliasing_example CFLAGS='-Wall -Wextra -Werror -pedantic -std=gnu89 -g -Wno-error=use-after-free'`. The diagnostics remained visible as warnings.

## Stack example

`main` calls `walk_stack(0, 3)` on line 35. Each `walk_stack` call has its own `depth`, `max_depth`, and `marker`. Each call to `dump_frame` has its own `label`, `depth`, `local_int`, `local_buf`, and `p_local`. The helper sets `p_local` to `&local_int`, writes the letter to `local_buf[0]`, and terminates the string at `local_buf[1]`. `label` points to a string literal with static storage duration. There are no explicit heap allocations in this example.

| Depth entered | Live `marker` values, oldest first | Helper `local_int` | Helper `local_buf[0]` | Observed `&marker` |
| --- | --- | --- | --- | --- |
| 0 | 0 | 100 | A | `0x7ffdc4c02fbc` |
| 1 | 0, 10 | 101 | B | `0x7ffdc4c02f8c` |
| 2 | 0, 10, 20 | 102 | C | `0x7ffdc4c02f5c` |
| 3 | 0, 10, 20, 30 | 103 | D | `0x7ffdc4c02f2c` |

The entry helper returns before `walk_stack` recurses. Its local variables end their lifetimes at that return. At depth 3 the recursion stops. The program prints exit events in order 3, 2, 1, 0. Each exit uses a fresh `dump_frame` call, and each depth's `marker` stays alive until that `walk_stack` call returns.

At depth 0, `&local_int` and `p_local` both printed `0x7ffdc4c02f84` in the entry helper and again in the exit helper. The two helpers reused the same stack address for separate objects. The entry and exit prints of `&marker` at that depth, by comparison, describe the same live `marker`.

## Aliasing example

| Event | Stack and pointers | Heap |
| --- | --- | --- |
| `main` calls `make_numbers(5)` | `a` and `b` start as `NULL`. The callee has its own `n`, `i`, and `arr`. | `malloc` creates one block `H` for five integers. The loop fills it with `[0, 11, 22, 33, 44]`. |
| `make_numbers` returns on line 19 | The local pointer `arr` ends its lifetime. `a` receives its returned pointer value. | `H` remains live. `main` is responsible for freeing it. |
| `b = a` on line 34 | `a` and `b` hold the same base address. Both index-2 reads return `22`. | Both pointers refer to one allocation. |
| `free(a)` on line 38 | The local pointer variables still exist. Their values become indeterminate when the allocation's lifetime ends. | `H` is deallocated. |
| Lines 40 to 45 | Line 40 evaluates `b` to print it. Line 42 attempts to read `b[2]`, line 44 attempts to write `b[3]`, and line 45 attempts to read `b[3]`. | These uses occur after `H` was freed. |

In one run, both pointers printed `0x561d3e0952b0` before the free. After the free, the program printed that address again, printed `10381932` for the attempted read and `1234` after the attempted write, then exited with status `0`. Those observations do not establish a valid address or a predictable outcome. [SEI CERT C MEM30-C](https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/memory-management-mem/mem30-c/)

## Heap example (optional)

`alice` and `bob` are local pointers in `main`. Each `person_new` call allocates a `Person` and a separate buffer for its name. Alice's name takes six bytes including the terminator. Bob's takes four. The callee's local pointer `p` ends its lifetime on return, while the two allocations remain live. The normal run printed separate addresses for both structures and both name buffers, with ages `30` and `41`.

Lines 66 and 67 free Bob's name and structure in that order. Line 69 calls `person_free_partial` for Alice. That function frees Alice's structure, which held the only usable pointer to her name buffer. The six-byte name allocation remains live and unreachable.

## Review of AI-assisted analysis

The initial ChatGPT summary said that after `free(a)`, the read of `b[2]` and the write to `b[3]` use freed memory. This was incomplete. Checking lines 38–45 against the four GCC warnings showed that line 40 already evaluates the indeterminate value of `b` for `%p`. The summary also missed the separate read of `b[3]` on line 45. The corrected map identifies each event individually.
