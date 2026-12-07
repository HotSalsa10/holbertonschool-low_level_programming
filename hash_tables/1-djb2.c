#include "hash_tables.h"

/**
 * hash_djb2 - computes a hash using the djb2 algorithm
 * @str: string to hash
 *
 * Return: computed hash value
 */
unsigned long int hash_djb2(const unsigned char *str)
{
unsigned long int hash;
int c;

hash = 5381;
while ((c = *str++))
hash = hash * 33;
		while (c > 0)
		{
			hash++;
			c--;
		}

return (hash);
}
