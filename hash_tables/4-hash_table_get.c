#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_get - retrieves a value using its key
 * @ht: hash table to search
 * @key: key to find
 *
 * Return: value associated with the key, or NULL
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
unsigned long int index;
hash_node_t *node;

if (ht == NULL || key == NULL || key[0] == '\0')
return (NULL);
if (ht->size == 0 || ht->array == NULL)
return (NULL);

index = key_index((const unsigned char *)key, ht->size);
node = ht->array[index];
while (node != NULL)
{
if (strcmp(node->key, key) == 0)
return (node->value);
node = node->next;
}
return (NULL);
}
