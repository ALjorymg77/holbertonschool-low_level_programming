#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "lists.h"

/**
 * add_node_end - Add a node at the end of a singly linked list.
 * @head: Address of the list's head pointer.
 * @str: String to duplicate in the new node.
 *
 * Return: The new node, or NULL on failure.
 */
list_t *add_node_end(list_t **head, const char *str)
{
	list_t *node;
	size_t length = 0;

	if (head == NULL || str == NULL)
		return (NULL);

	while (str[length] != '\0')
		length++;
	if (length > UINT_MAX)
		return (NULL);

	node = malloc(sizeof(*node));
	if (node == NULL)
		return (NULL);

	node->str = strdup(str);
	if (node->str == NULL)
	{
		free(node);
		return (NULL);
	}

	node->len = (unsigned int)length;
	node->next = NULL;
	while (*head != NULL)
		head = &(*head)->next;
	*head = node;
	return (node);
}
