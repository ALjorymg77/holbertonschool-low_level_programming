#include "hash_tables.h"

/**
 * hash_djb2 - Compute the djb2 hash of a string.
 * @str: Null-terminated byte string to hash.
 *
 * Return: The hash value.
 */
unsigned long int hash_djb2(const unsigned char *str)
{
	unsigned long int hash = 5381;

	while (*str != '\0')
	{
		hash = ((hash << 5) + hash) + *str;
		str++;
	}
	return (hash);
}
