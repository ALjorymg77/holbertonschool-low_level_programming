#include "lists.h"

/**
 * get_dnodeint_at_index - Find the node at a zero-based index.
 * @head: Pointer to the first node of the list.
 * @index: Index of the requested node.
 *
 * Return: Pointer to the node, or NULL if it does not exist.
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	while (head != NULL && index > 0)
	{
		head = head->next;
		index--;
	}
	return (head);
}
