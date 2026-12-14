#include "main.h"

/**
 * prime_check_divisor - Test successive odd divisors of a number.
 * @n: The odd number being tested.
 * @divisor: The next odd divisor to try.
 *
 * Return: 1 if no divisor is found, otherwise 0.
 */
int prime_check_divisor(int n, int divisor)
{
	if (divisor > n / divisor)
		return (1);
	if (n % divisor == 0)
		return (0);

	return (prime_check_divisor(n, divisor + 2));
}

/**
 * is_prime_number - Determine whether an integer is prime.
 * @n: The integer to test.
 *
 * Return: 1 if n is prime, otherwise 0.
 */
int is_prime_number(int n)
{
	if (n == 2)
		return (1);
	if (n < 2 || n % 2 == 0)
		return (0);

	return (prime_check_divisor(n, 3));
}
