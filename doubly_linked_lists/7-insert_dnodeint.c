#include <stdlib.h>
#include "lists.h"

/**
 * insert_dnodeint_at_index - inserts a node at a given index
 * @h: pointer to the first node
 * @idx: index where the new node is inserted
 * @n: integer stored in the new node
 *
 * Return: address of the new node, or NULL on failure
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
dlistint_t *new_node;
dlistint_t *current;
unsigned int i;

if (h == NULL)
return (NULL);
if (idx == 0)
return (add_dnodeint(h, n));

current = *h;
i = 0;
while (current != NULL && i < idx)
{
current = current->next;
i++;
}
if (i != idx)
return (NULL);
if (current == NULL)
return (add_dnodeint_end(h, n));

new_node = malloc(sizeof(dlistint_t));
if (new_node == NULL)
return (NULL);

new_node->n = n;
new_node->next = current;
new_node->prev = current->prev;
current->prev->next = new_node;
current->prev = new_node;

return (new_node);
}
