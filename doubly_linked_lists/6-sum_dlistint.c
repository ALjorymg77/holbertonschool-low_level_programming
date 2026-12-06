#include "lists.h"

/**
 * sum_dlistint - Sum the integers in a doubly linked list.
 * @head: Pointer to the first node of the list.
 *
 * Return: Sum of the stored integers, or 0 for an empty list.
 */
int sum_dlistint(dlistint_t *head)
{
	unsigned int sum = 0;

	/* Use unsigned addition so intermediate totals can wrap safely. */
	while (head != NULL)
	{
		sum += (unsigned int)head->n;
		head = head->next;
	}
	return ((int)sum);
}
