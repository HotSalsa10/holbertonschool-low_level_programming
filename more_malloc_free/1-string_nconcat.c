#include "main.h"
#include <stdlib.h>

/**
 * string_nconcat - concatenates two strings up to n bytes of s2
 * @s1: first string
 * @s2: second string
 * @n: maximum number of bytes to copy from s2
 *
 * Return: pointer to the new string, or NULL on failure
 */
char *string_nconcat(char *s1, char *s2, unsigned int n)
{
char *result;
unsigned int len1, len2, i;

len1 = 0;
len2 = 0;
if (s1 != NULL)
while (s1[len1] != 0)
len1++;
if (s2 != NULL)
while (s2[len2] != 0)
len2++;
if (len2 > n)
len2 = n;

result = malloc(sizeof(char) * (len1 + len2 + 1));
if (result == NULL)
return (NULL);

for (i = 0; i < len1; i++)
result[i] = s1[i];
for (i = 0; i < len2; i++)
result[len1 + i] = s2[i];
result[len1 + len2] = 0;

return (result);
}
