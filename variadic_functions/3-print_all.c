#include "variadic_functions.h"
#include <stdio.h>

/**
 * print_all - Prints arguments according to their type codes
 * @format: String containing the type codes
 * @...: Arguments to print
 */
void print_all(const char * const format, ...)
{
	va_list args;
	unsigned int i;
	char *str;
	const char *separator;

	i = 0;
	separator = "";
	va_start(args, format);
	while (format != NULL && format[i] != '\0')
	{
		switch (format[i])
		{
		case 'c':
			printf("%s%c", separator, va_arg(args, int));
			break;
		case 'i':
			printf("%s%d", separator, va_arg(args, int));
			break;
		case 'f':
			printf("%s%f", separator, va_arg(args, double));
			break;
		case 's':
			str = va_arg(args, char *);
			if (str == NULL)
				str = "(nil)";
			printf("%s%s", separator, str);
			break;
		default:
			i++;
			continue;
		}
		separator = ", ";
		i++;
	}
	va_end(args);
	printf("\n");
}
