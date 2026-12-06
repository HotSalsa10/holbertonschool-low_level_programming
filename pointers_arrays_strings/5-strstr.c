#include "main.h"

/**
 * _strstr - locates a substring in a string
 * @haystack: string to search
 * @needle: substring to find
 *
 * Return: pointer to the first match, or NULL
 */
char *_strstr(char *haystack, char *needle)
{
char *start;
char *h;
char *n;

if (*needle == 0)
return (haystack);
while (*haystack != 0)
{
start = haystack;
h = haystack;
n = needle;
while (*h != 0 && *n != 0 && *h == *n)
{
h++;
n++;
}
if (*n == 0)
return (start);
haystack++;
}
return (0);
}
