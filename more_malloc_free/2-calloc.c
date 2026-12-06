#include "main.h"
#include <limits.h>
#include <stdlib.h>

/**
 * _calloc - allocates memory for an array and sets it to zero
 * @nmemb: number of array elements
 * @size: size of each element in bytes
 *
 * Return: pointer to allocated memory, or NULL on failure
 */
void *_calloc(unsigned int nmemb, unsigned int size)
{
char *array;
unsigned int total, i;

if (nmemb == 0 || size == 0)
return (NULL);

if (nmemb > UINT_MAX / size)
return (NULL);

total = nmemb * size;
array = malloc(total);
if (array == NULL)
return (NULL);

for (i = 0; i < total; i++)
array[i] = 0;

return (array);
}
