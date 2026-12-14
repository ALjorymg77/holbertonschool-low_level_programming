#include <limits.h>
#include "main.h"

/**
 * factorial - Compute the factorial of a nonnegative integer.
 * @n: The number to compute the factorial of.
 *
 * Return: The factorial, or -1 if the result is invalid or too large.
 */
int factorial(int n)
{
	int previous;

	/* At the bit width of int, n! already exceeds INT_MAX. */
	if (n < 0 || n >= (int)(sizeof(n) * CHAR_BIT))
		return (-1);
	if (n == 0)
		return (1);

	previous = factorial(n - 1);
	if (previous == -1 || previous > INT_MAX / n)
		return (-1);

	return (n * previous);
}
