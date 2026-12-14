#include <limits.h>
#include "main.h"

/**
 * _pow_recursion - Raise an integer to a nonnegative power.
 * @x: The base.
 * @y: The exponent.
 *
 * Return: The result, or -1 for a negative exponent or an overflow.
 */
int _pow_recursion(int x, int y)
{
	int half;
	int square;

	if (y < 0)
		return (-1);
	if (y == 0 || x == 1)
		return (1);
	if (y == 1 || x == 0)
		return (x);
	if (x == -1)
		return (y % 2 == 0 ? 1 : -1);

	half = _pow_recursion(x, y / 2);
	if (half == -1 || (half > 0 && half > INT_MAX / half) ||
	    (half < 0 && half < INT_MAX / half))
		return (-1);

	square = half * half;
	if (y % 2 == 0)
		return (square);
	if (x > INT_MAX / square || x < INT_MIN / square)
		return (-1);

	return (square * x);
}
