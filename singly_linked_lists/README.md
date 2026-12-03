# Singly linked lists

This directory contains C functions for working with a singly linked list.
`lists.h` defines `list_t`, whose nodes store a string, its length, and a
pointer to the next node.

## Print list

`0-print_list.c` implements `size_t print_list(const list_t *h)`. It prints
each node as `[length] string` on its own line and returns the number of
nodes visited. It prints `[0] (nil)` for a node with a null string pointer.
An empty list produces no output and returns zero.
