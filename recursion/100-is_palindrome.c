#include "main.h"

/**
 * get_length - returns the length of a string
 * @s: the string
 *
 * Return: the length of s
 */
int get_length(char *s)
{
	if (*s == '\0')
		return (0);
	return (1 + get_length(s + 1));
}

/**
 * check_ends - compares the chars from both ends of a string
 * @s: the string
 * @start: index of the left char
 * @end: index of the right char
 *
 * Return: 1 if all the pairs match, otherwise 0
 */
int check_ends(char *s, int start, int end)
{
	if (start >= end)
		return (1);
	if (s[start] != s[end])
		return (0);
	return (check_ends(s, start + 1, end - 1));
}

/**
 * is_palindrome - checks if a string is a palindrome
 * @s: the string
 *
 * Return: 1 if s is a palindrome, otherwise 0
 */
int is_palindrome(char *s)
{
	return (check_ends(s, 0, get_length(s) - 1));
}
