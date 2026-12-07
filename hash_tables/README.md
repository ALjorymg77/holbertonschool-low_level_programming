# C - Hash tables

A hash table stores key-value pairs in an array of buckets. Entries that
map to the same bucket can be linked through their `next` pointers.

## Task 0 - Create a hash table

`hash_table_create` allocates a table and its bucket array. Each bucket
starts as `NULL`. The function returns `NULL` for an invalid size or
when allocation fails.

The caller owns the returned table and its bucket array.
