#include "function_pointers.h"

/**
 * array_iterator - executes an action on each array element
 * @array: array of integers
 * @size: number of elements in the array
 * @action: function to execute on each element
 *
 * Return: Nothing
 */
void array_iterator(int *array, size_t size, void (*action)(int))
{
size_t i;

if (array == 0 || action == 0)
return;
for (i = 0; i < size; i++)
action(array[i]);
}
