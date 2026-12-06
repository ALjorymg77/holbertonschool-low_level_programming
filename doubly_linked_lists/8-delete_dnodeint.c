#include <stdlib.h>
#include "lists.h"

/**
 * delete_dnodeint_at_index - Delete the node at a zero-based index.
 * @head: Address of the pointer to the first node.
 * @index: Index of the node to delete.
 *
 * Return: 1 on success, or -1 if the node does not exist.
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *node;

	if (head == NULL)
		return (-1);

	node = *head;
	while (node != NULL && index > 0)
	{
		node = node->next;
		index--;
	}
	if (node == NULL)
		return (-1);

	if (node->prev == NULL)
		*head = node->next;
	else
		node->prev->next = node->next;
	if (node->next != NULL)
		node->next->prev = node->prev;

	free(node);
	return (1);
}
