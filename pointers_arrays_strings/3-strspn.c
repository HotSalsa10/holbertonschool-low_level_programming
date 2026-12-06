#include "main.h"

/**
 * _strspn - gets the length of a prefix substring
 * @s: string to search
 * @accept: bytes to accept
 *
 * Return: number of bytes in the initial segment of s
 */
unsigned int _strspn(char *s, char *accept)
{
unsigned int count;
int found;
char *p;

count = 0;
while (s[count] != 0)
{
found = 0;
p = accept;
while (*p != 0)
{
if (s[count] == *p)
found = 1;
p++;
}
if (found == 0)
return (count);
count++;
}
return (count);
}
