#include "main.h"
#include <stdlib.h>

/**
 * malloc_checked - allocates memory and exits on failure
 * @b: number of bytes to allocate
 *
 * Return: pointer to allocated memory
 */
void *malloc_checked(unsigned int b)
{
void *ptr;

ptr = malloc(b);
if (ptr == NULL)
exit(98);

return (ptr);
}
