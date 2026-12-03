# Task 1 — Valgrind & AI Memory Tracer

## Setup

The supplied `Makefile` built the debug binaries on x86-64 Linux with GCC 14.2.0. The flags below keep the intentional use-after-free diagnostics as warnings for the aliasing target. The runs used Valgrind 3.24.0 Memcheck and matching glibc debug symbols. The source matches the examples in [Task 0's memory maps](memory_maps.md).

```sh
make heap_example
make aliasing_example CFLAGS='-Wall -Wextra -Werror -pedantic -std=gnu89 -g -Wno-error=use-after-free'
valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes ./heap_example
valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes ./aliasing_example
```

Full leak checking reports the allocation site. Origin tracking provides additional details for uninitialized-value errors if detected. [Valgrind Memcheck manual](https://valgrind.org/docs/manual/mc-manual.html)

## `heap_example.c`

Memcheck reported `6 bytes in 1 blocks are definitely lost` and one error context. The allocation backtrace was `malloc` → `person_new` (`heap_example.c:21`) → `main` (`heap_example.c:51`). The other leak categories were zero.

**Object and cause.** Line 51 calls `person_new("Alice", 30)`. Line 14 allocates a `Person` structure and line 21 separately allocates the six-byte name buffer for `Alice` plus the terminating `\0`. As in Task 0, `alice` holds the structure pointer, and the structure's `name` member holds the only usable pointer to the name buffer. The call on line 69 reaches `free(p)` at line 41, which ends the structure's lifetime and loses that reference. The name buffer remains allocated, which accounts for the six bytes reported as definitely lost. Bob's name and structure are freed separately on lines 66 and 67. Memcheck reported no invalid reads, invalid writes, or uninitialized-value errors in this run.

## `aliasing_example.c`

All three error contexts refer to the same 20-byte heap block. `make_numbers` allocates it on line 12 when called from line 30 with `n = 5`. Its five `int` elements are four bytes each on this build. Line 34 copies `a` into `b`, so the separate pointer variables refer to that one array. `free(a)` on line 38 ends the array's lifetime for both aliases.

| Memcheck diagnostic | Source operation | Block offset | Lifetime violation |
| --- | --- | ---: | --- |
| `Invalid read of size 4` | Line 42, `b[2]` in `printf` | 8 bytes | Reads the former third `int` after the array was freed. |
| `Invalid write of size 4` | Line 44, `b[3] = 1234` | 12 bytes | Writes to the former fourth `int` after the array was freed. |
| `Invalid read of size 4` | Line 45, `b[3]` in `printf` | 12 bytes | Reads the same former fourth `int` again. The preceding write does not restore the allocation's lifetime. |

The three backtraces identify line 38 as the deallocation and line 12 as the allocation. The indices were within the original array bounds, so the error in each case is use-after-free. The run printed `22` for the read on line 42 and `1234` for the read on line 45. These observed numbers do not make either read valid. Memcheck reported `0 bytes in 0 blocks` in use at exit and no uninitialized-value errors. The array was freed, which accounts for the zero-leak result alongside the three invalid accesses.

## AI interpretation and correction

The initial ChatGPT hypothesis matched GCC's four use-after-free warnings to four expected Memcheck invalid accesses, including the `%p` print on line 40. The run showed three. Reading lines 38–45 and checking the Task 0 aliasing map explained the difference. Line 40 evaluates the dangling pointer `b` to print its representation. It makes no access to an element of the freed array. Lines 42, 44, and 45 perform the reads and write that Memcheck reports. The pointer value becomes indeterminate under C's lifetime rules even though Memcheck issued no diagnostic on line 40 in this run. [WG14 N1570, §6.2.4](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf) · [SEI CERT C MEM30-C](https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/memory-management-mem/mem30-c/)
