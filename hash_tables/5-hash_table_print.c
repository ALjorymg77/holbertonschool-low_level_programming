#include <stdio.h>
#include "hash_tables.h"

/**
 * hash_table_print - Print the entries of a hash table in bucket order.
 * @ht: Hash table to print.
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int index;
	const hash_node_t *node;
	int printed = 0;

	if (ht == NULL)
		return;

	printf("{");
	for (index = 0; index < ht->size; index++)
	{
		for (node = ht->array[index]; node != NULL; node = node->next)
		{
			if (printed)
				printf(", ");
			printf("'%s': '%s'", node->key, node->value);
			printed = 1;
		}
	}
	printf("}\n");
}
