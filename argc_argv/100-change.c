#include <stdio.h>
#include <stdlib.h>

/**
 * main - Prints the minimum number of coins for an amount
 * @argc: Number of command-line arguments
 * @argv: Array of command-line arguments
 *
 * Return: 0 on success, or 1 if the argument count is incorrect
 */
int main(int argc, char *argv[])
{
	int cents;
	int count;
	int i;
	int coins[] = {25, 10, 5, 2, 1};

	if (argc != 2)
	{
		printf("Error\n");
		return (1);
	}

	cents = atoi(argv[1]);
	if (cents < 0)
	{
		printf("0\n");
		return (0);
	}

	count = 0;
	for (i = 0; i < 5; i++)
	{
		count += cents / coins[i];
		cents %= coins[i];
	}

	printf("%d\n", count);
	return (0);
}
