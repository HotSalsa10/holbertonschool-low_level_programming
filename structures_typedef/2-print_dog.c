#include "dog.h"
#include <stdio.h>

/**
 * print_dog - prints the details of a dog
 * @d: pointer to the dog structure
 *
 * Return: Nothing
 */
void print_dog(struct dog *d)
{
if (d == 0)
return;

printf("Name: %s\n", d->name != 0 ? d->name : "(nil)");
printf("Age: %f\n", d->age);
printf("Owner: %s\n", d->owner != 0 ? d->owner : "(nil)");
}
