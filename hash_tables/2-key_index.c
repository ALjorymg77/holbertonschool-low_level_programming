#include <stddef.h>
#include "hash_tables.h"

/**
 * key_index - Find the bucket index for a key.
 * @key: Null-terminated key to hash.
 * @size: Number of buckets in the hash table.
 *
 * Return: The bucket index, or 0 if key is NULL or size is zero.
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	if (key == NULL || size == 0)
		return (0);
	return (hash_djb2(key) % size);
}
