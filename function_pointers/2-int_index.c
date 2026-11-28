#include "function_pointers.h"

/**
 * int_index - Searches an array using a comparison function
 * @array: Array of integers
 * @size: Number of elements in the array
 * @cmp: Function used to check each element
 *
 * Return: Index of the first match, or -1 if no match is found
 */
int int_index(int *array, int size, int (*cmp)(int))
{
	int i;

	if (array == NULL || cmp == NULL || size <= 0)
		return (-1);

	for (i = 0; i < size; i++)
	{
		if (cmp(array[i]) != 0)
			return (i);
	}

	return (-1);
} 
