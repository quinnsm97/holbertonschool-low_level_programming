#include "hash_tables.h"

/**
* hash_table_create - creates a hash table
* @size: size of the array
*
* Return: a pointer to the newly created hash table or NULL if failed
*/

hash_table_t *hash_table_create(unsigned long int size)
{
	hash_table_t *table = malloc(sizeof(hash_table_t));

	if (size == 0)
	{
		return (NULL);
	}

	if (table == NULL)
	{
		return (NULL);
	}

	table->array = calloc(size, sizeof(table->array));

	if (table->array == NULL)
	{
		free(table);
		return (NULL);
	}

	return (table);
}
