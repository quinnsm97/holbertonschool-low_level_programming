#include "hash_tables.h"

/**
* hash_table_print - prints a hash table
* @ht: hash table to be printed
*/

void hash_table_print(const hash_table_t *ht)
{
	hash_node_t *current;
	unsigned long int i;
	int printed = 0;

	if (ht == NULL)
	{
		return;
	}

	printf("{");
	i = 0;
	while (i < ht->size - 1)
	{
		current = ht->array[i];

		while (current != NULL)
		{
			if (printed == 1)
			{
				printf(", ");
			}
			printf("'%s': '%s'", current->key, current->value);
			printed = 1;
			current = current->next;
		}
		i++;
	}
	printf("}\n");

}
