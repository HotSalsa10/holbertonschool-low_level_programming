#include "main.h"

/**
 * _strpbrk - searches a string for any byte in another string
 * @s: string to search
 * @accept: bytes to find
 *
 * Return: pointer to the first matching byte, or NULL
 */
char *_strpbrk(char *s, char *accept)
{
char *p;

while (*s != 0)
{
p = accept;
while (*p != 0)
{
if (*s == *p)
return (s);
p++;
}
s++;
}
return (0);
}
