#include "main.h"

/**
 * is_separator - checks if a character separates words
 * @c: character to check
 *
 * Return: 1 if separator, otherwise 0
 */
static int is_separator(char c)
{
switch (c)
{
case ' ':
case '\t':
case '\n':
case ',':
case ';':
case '.':
case '!':
case '?':
case '"':
case '(':
case ')':
case '{':
case '}':
return (1);
default:
return (0);
}
}

/**
 * cap_string - capitalizes the first letter of each word
 * @str: string to capitalize
 *
 * Return: pointer to the modified string
 */
char *cap_string(char *str)
{
int i;

i = 0;
while (str[i] != '\0')
{
if (i == 0 || is_separator(str[i - 1]))
{
if (str[i] >= 'a' && str[i] <= 'z')
str[i] -= 32;
}
i++;
}
return (str);
}
