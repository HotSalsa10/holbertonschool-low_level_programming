#include "main.h"
#include <stdlib.h>

/**
 * array_range - creates an array of integers from min to max
 * @min: minimum value in the array
 * @max: maximum value in the array
 *
 * Return: pointer to the array, or NULL on failure
 */
int *array_range(int min, int max)
{
int *array;
unsigned long count, i;

if (min > max)
return (NULL);

count = (unsigned long)((long)max - (long)min + 1);
array = malloc(sizeof(int) * count);
if (array == NULL)
return (NULL);

for (i = 0; i < count; i++)
array[i] = (int)((long)min + (long)i);

return (array);
}
