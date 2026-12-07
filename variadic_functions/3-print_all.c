#include <stdio.h>
#include "variadic_functions.h"

/**
 * print_separator - prints a separator when needed
 * @printed: indicates if a value was printed
 */
static void print_separator(int *printed)
{
if (*printed)
printf(", ");
*printed = 1;
}

/**
 * print_string - prints a string or (nil)
 * @str: string to print
 */
static void print_string(char *str)
{
if (str == NULL)
str = "(nil)";
printf("%s", str);
}

/**
 * print_all - prints values based on format characters
 * @format: list of argument types
 *
 * Return: Nothing
 */
void print_all(const char * const format, ...)
{
va_list args;
int printed;
char *str;
const char *p;

printed = 0;
p = format;
va_start(args, format);
while (p != NULL && *p)
{
switch (*p)
{
case 'c':
print_separator(&printed);
printf("%c", va_arg(args, int));
break;
case 'i':
print_separator(&printed);
printf("%d", va_arg(args, int));
break;
case 'f':
print_separator(&printed);
printf("%f", va_arg(args, double));
break;
case 's':
print_separator(&printed);
str = va_arg(args, char *);
print_string(str);
break;
}
p++;
}
va_end(args);
printf("\n");
}
