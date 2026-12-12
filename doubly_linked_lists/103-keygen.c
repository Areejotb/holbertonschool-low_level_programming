#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * max_rand - seeds rand with the biggest character of the username
 * @s: username
 * @len: username length
 *
 * Return: index in the alphabet
 */
static int max_rand(char *s, int len)
{
	int i, max = s[0];

	for (i = 0; i < len; i++)
		if (s[i] > max)
			max = s[i];
	srand(max ^ 14);
	return (rand() & 63);
}

/**
 * first_rand - calls rand as many times as the first character
 * @c: first character of the username
 *
 * Return: index in the alphabet
 */
static int first_rand(char c)
{
	int i, r = 0;

	for (i = 0; i < c; i++)
		r = rand();
	return ((r ^ 229) & 63);
}

/**
 * main - generates a key for crackme5
 * @argc: number of arguments
 * @argv: arguments
 *
 * Return: 0 on success, 1 on wrong usage
 */
int main(int argc, char *argv[])
{
	char *abc =
		"A-CHRDw87lNS0E9B2TibgpnMVys5XzvtOGJcYLU+4mjW6fxqZeF3Qa1rPhdKIouk";
	char key[7];
	int i, len, sum = 0, squares = 0;
	unsigned int product = 1;

	if (argc != 2)
		return (1);
	len = strlen(argv[1]);
	for (i = 0; i < len; i++)
	{
		sum += argv[1][i];
		product *= argv[1][i];
		squares += argv[1][i] * argv[1][i];
	}
	key[0] = abc[(len ^ 59) & 63];
	key[1] = abc[(sum ^ 79) & 63];
	key[2] = abc[(product ^ 85) & 63];
	key[3] = abc[max_rand(argv[1], len)];
	key[4] = abc[(squares ^ 239) & 63];
	key[5] = abc[first_rand(argv[1][0])];
	key[6] = '\0';
	printf("%s", key);
	return (0);
}
