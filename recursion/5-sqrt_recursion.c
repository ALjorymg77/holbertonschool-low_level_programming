#include "main.h"

/**
 * find_sqrt - Search an interval for an exact square root.
 * @n: The positive number whose root is sought.
 * @low: The smallest candidate.
 * @high: The largest candidate.
 *
 * Return: The exact square root, or -1 if none is in the interval.
 */
static int find_sqrt(int n, int low, int high)
{
	int mid;
	int quotient;

	if (low > high)
		return (-1);

	mid = low + (high - low) / 2;
	quotient = n / mid;
	if (mid == quotient && n % mid == 0)
		return (mid);
	if (mid > quotient)
		return (find_sqrt(n, low, mid - 1));

	return (find_sqrt(n, mid + 1, high));
}

/**
 * _sqrt_recursion - Return the natural square root of a number.
 * @n: The number to check.
 *
 * Return: The exact square root, or -1 if no natural root exists.
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);
	if (n < 2)
		return (n);

	return (find_sqrt(n, 1, n / 2));
}
