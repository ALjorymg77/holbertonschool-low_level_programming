#include <stdio.h>

static void print_quote(void) __attribute__((constructor));

/**
 * print_quote - Print the tortoise's lines before main runs.
 */
static void print_quote(void)
{
	printf("%s\n%s\n", "You're beat! and yet, you must allow,",
	       "I bore my house upon my back!");
}
