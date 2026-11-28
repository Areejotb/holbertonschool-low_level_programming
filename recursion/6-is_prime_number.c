#include "main.h"

/**
 * check_prime - checks recursively if a number is divisible by any divisor
 * @n: number to check
 * @div: current divisor candidate
 *
 * Return: 1 if prime, 0 otherwise
 */
int check_prime(int n, int div)
{
	if (n % div == 0)
		return (0);
	if (div > n / div)
		return (1);
	return (check_prime(n, div + 1));
}

/**
 * is_prime_number - returns 1 if the input integer is a prime number
 * @n: integer to check
 *
 * Return: 1 if n is prime, 0 otherwise
 */
int is_prime_number(int n)
{
	if (n <= 1)
		return (0);
	return (check_prime(n, 2));
}
