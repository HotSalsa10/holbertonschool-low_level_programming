#include "function_pointers.h"

/**
 * print_name - prints a name using a given function
 * @name: name to print
 * @f: function used to print the name
 *
 * Return: Nothing
 */
void print_name(char *name, void (*f)(char *))
{
if (name == 0 || f == 0)
return;
f(name);
}
