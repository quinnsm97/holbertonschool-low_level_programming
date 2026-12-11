#include "hash_tables.h"

/**
* hash_table_delete - deletes a hash table
* @ht: pointer to table to be deleted
*/

void hash_table_delete(hash_table_t *ht)
{
	hash_node_t *current;
	hash_node_t *nextnode;
	unsigned long int i;

	if (ht == NULL)
	{
		return;
	}

	i = 0;
	while (i < ht->size)
	{
		current = ht->array[i];
		while (current != NULL)
		{
			nextnode = current->next;
			free(current->key);
			free(current->value);
			free(current);
			current = nextnode;
		}
		i++;
	}
	free(ht->array);
	free(ht);
}
