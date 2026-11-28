#include "variadic_functions.h"
#include <stdio.h>

/**
 * print_numbers - Prints integers followed by a new line
 * @separator: String printed between numbers
 * @n: Number of integers to print
 * @...: Integers to print
 */
void print_numbers(const char *separator, const unsigned int n, ...)
{
	va_list args;
	unsigned int i;

	va_start(args, n);

	for (i = 0; i < n; i++)
	{
		printf("%d", va_arg(args, int));
		if (separator != NULL && i + 1 < n)
			printf("%s", separator);
	}

	va_end(args);
	printf("\n");
}
