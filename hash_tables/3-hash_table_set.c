#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_set - Add or update a key-value pair in a hash table.
 * @ht: Table to modify.
 * @key: Nonempty key to add or update.
 * @value: Value to copy into the table.
 *
 * Return: 1 on success, or 0 on failure.
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *node;
	unsigned long int index;
	char *copy;

	if (ht == NULL || ht->array == NULL || ht->size == 0 ||
	    key == NULL || *key == '\0' || value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	node = ht->array[index];
	while (node != NULL && strcmp(node->key, key) != 0)
		node = node->next;
	copy = strdup(value);
	if (copy == NULL)
		return (0);
	if (node != NULL)
	{
		free(node->value);
		node->value = copy;
		return (1);
	}

	node = malloc(sizeof(*node));
	if (node == NULL)
	{
		free(copy);
		return (0);
	}
	node->key = strdup(key);
	if (node->key == NULL)
	{
		free(copy);
		free(node);
		return (0);
	}
	node->value = copy;
	node->next = ht->array[index];
	ht->array[index] = node;
	return (1);
}
