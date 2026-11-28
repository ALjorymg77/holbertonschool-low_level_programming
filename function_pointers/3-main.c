#include "3-calc.h"

/**
 * main - Performs a calculation using command-line arguments
 * @argc: Number of arguments
 * @argv: Array of argument strings
 *
 * Return: 0 on success
 */
int main(int argc, char *argv[])
{
	int a;
	int b;
	int (*operation)(int, int);

	if (argc != 4)
	{
		printf("Error\n");
		exit(98);
	}

	operation = get_op_func(argv[2]);
	if (operation == NULL)
	{
		printf("Error\n");
		exit(99);
	}

	a = atoi(argv[1]);
	b = atoi(argv[3]);
	printf("%d\n", operation(a, b));

	return (0);
}
