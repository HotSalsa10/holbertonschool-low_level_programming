#include <stdio.h>
#include <stdlib.h>

/**
 * main - Multiplies two numbers.
 * @argc: Argument count.
 * @argv: Argument vector.
 * Return: 0 on success, 1 on error.
 */
int main(int argc, char *argv[])
{
	int result;

	if (argc != 3)
	{
		puts("Error");
		return (1);
	}

	result = atoi(argv[1]) * atoi(argv[2]);
	printf("%d", result);
	putchar(10);
	return (0);
}
