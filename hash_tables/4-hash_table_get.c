#include "hash_tables.h"

/**
* hash_table_get - retrieves a value associated with a key
* @ht: hash table to look into
* @key: key to search for
*
* Return: the value associated with the element or NULL if cant be found
*/

char *hash_table_get(const hash_table_t *ht, const char *key)
{
	hash_node_t *current;
	unsigned int idx;


	if (ht == NULL || key == NULL || key[0] == '\0')
	{
		return (NULL);
	}

	idx = key_index((unsigned const char *)key, ht->size);

	current = ht->array[idx];

	while (current != NULL)
	{
		if (strcmp(current->key, key) == 0)
		{
			return (current->value);
		}
		current = current->next;
	}
	return (NULL);
}
