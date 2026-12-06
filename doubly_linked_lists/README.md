# C - Doubly linked lists

Each `dlistint_t` node stores an integer and has pointers to its previous
and next nodes. The head has a null `prev` pointer, and the tail has a
null `next` pointer.

## Task 0 - Print list

`print_dlistint` follows `next` from the supplied head and prints the
integer in each node on its own line. It returns the number of nodes
visited. An empty list prints nothing and returns `0`.

- `lists.h` defines `dlistint_t` and declares `print_dlistint`.
- `0-print_dlistint.c` implements the traversal and output.
