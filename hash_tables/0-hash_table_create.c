#include <stdlib.h>
#include "hash_tables.h"

/**
 * hash_table_create - Create a hash table with empty buckets.
 * @size: Number of buckets to allocate.
 *
 * Return: Pointer to the new table, or NULL on failure.
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	hash_table_t *table;
	unsigned long int index;

	if (size == 0 || size > (size_t)-1 / sizeof(hash_node_t *))
		return (NULL);

	table = malloc(sizeof(*table));
	if (table == NULL)
		return (NULL);

	table->array = malloc(size * sizeof(*table->array));
	if (table->array == NULL)
	{
		free(table);
		return (NULL);
	}

	table->size = size;
	for (index = 0; index < size; index++)
		table->array[index] = NULL;
	return (table);
}
