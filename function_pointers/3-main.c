#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "3-calc.h"

/**
 * main - performs a simple arithmetic operation
 * @argc: number of command-line arguments
 * @argv: command-line arguments
 *
 * Return: 0 on success
 */
int main(int argc, char *argv[])
{
int (*op)(int, int);

if (argc != 4)
{
printf("Error\n");
exit(98);
}
op = get_op_func(argv[2]);
if (op == NULL)
{
printf("Error\n");
exit(99);
}
if ((strcmp(argv[2], "/") == 0 || strcmp(argv[2], "%") == 0)
&& atoi(argv[3]) == 0)
{
printf("Error\n");
exit(100);
}
printf("%d\n", op(atoi(argv[1]), atoi(argv[3])));
return (0);
}
