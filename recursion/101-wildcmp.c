#include "main.h"

/**
 * wildcmp - compares two strings, s2 can have * that matches any string
 * @s1: the first string
 * @s2: the second string, can contain *
 *
 * Return: 1 if the strings can be considered identical, otherwise 0
 */
int wildcmp(char *s1, char *s2)
{
	if (*s2 == '\0')
		return (*s1 == '\0');
	if (*s2 == '*')
	{
		/* many * in a row work the same as one */
		if (*(s2 + 1) == '*')
			return (wildcmp(s1, s2 + 1));
		/* the * matches nothing, or it eats one more char of s1 */
		if (wildcmp(s1, s2 + 1))
			return (1);
		if (*s1 != '\0')
			return (wildcmp(s1 + 1, s2));
		return (0);
	}
	if (*s1 == *s2)
		return (wildcmp(s1 + 1, s2 + 1));
	return (0);
}
