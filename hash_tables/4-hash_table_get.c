#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_get - Find the value associated with a key.
 * @ht: Hash table to search.
 * @key: Key to look up.
 *
 * Return: The stored value, or NULL if the key could not be found.
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	unsigned long int index;
	const hash_node_t *node;

	if (ht == NULL || ht->array == NULL || ht->size == 0 ||
	    key == NULL || *key == '\0')
		return (NULL);

	index = key_index((const unsigned char *)key, ht->size);
	node = ht->array[index];
	while (node != NULL && strcmp(node->key, key) != 0)
		node = node->next;
	if (node == NULL)
		return (NULL);
	return (node->value);
}
