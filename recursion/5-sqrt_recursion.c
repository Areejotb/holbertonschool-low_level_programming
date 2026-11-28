#include "main.h"

/**
 * _sqrt_helper - finds the natural square root of a number recursively
 * @n: target number
 * @guess: candidate square root
 *
 * Return: natural square root if found, or -1 otherwise
 */
int _sqrt_helper(long n, long guess)
{
	if (guess * guess == n)
		return ((int)guess);
	if (guess * guess > n)
		return (-1);
	return (_sqrt_helper(n, guess + 1));
}

/**
 * _sqrt_recursion - returns the natural square root of a number
 * @n: number to find the square root of
 *
 * Return: natural square root of n, or -1 if none exists
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);
	return (_sqrt_helper((long)n, 0));
}
