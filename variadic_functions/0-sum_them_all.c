#include "variadic_functions.h"

/**
 * sum_them_all - Returns the sum of its variadic arguments
 * @n: Number of integers to sum
 * @...: Integers to sum
 *
 * Return: Sum of the integers, or 0 when n is 0
 */
int sum_them_all(const unsigned int n, ...)
{
	va_list args;
	unsigned int i;
	int sum;

	sum = 0;
	va_start(args, n);

	for (i = 0; i < n; i++)
		sum += va_arg(args, int);

	va_end(args);
	return (sum);
}
