#include "hash_tables.h"

/**
* hash_table_set - adds an element to the hash table
* @ht: the table to add or update the key/value of
* @key: key, cannot be empty
* @value: value associated with the key
*
* Return: 1 if success else 0
*/

int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned int idx;
	hash_node_t *current;
	hash_node_t *newnode;
	char *nvalue;

	if (ht == NULL || key == NULL)
	{
		return (0);
	}

	nvalue = strdup(value);

	if (nvalue == NULL)
	{
		return(0);
	}

	idx = key_index((unsigned const char *)key, ht->size);
	current = ht->array[idx];

	while (current != NULL)
	{
		if (strcmp(current->key, key) == 0)
		{
			free(current->value);
			current->value = (char *)nvalue;
			return (1);
		}
		current = current->next;
	}

	newnode = malloc(sizeof(hash_node_t));

	if (newnode == NULL)
	{
		free(nvalue);
		return (0);
	}

	newnode->key = strdup(key);
	if (newnode->key == NULL)
	{
		free(nvalue);
		free(newnode);
		return (0);
	}
	newnode->value = (char *)nvalue;

	newnode->next = ht->array[idx];
	ht->array[idx] = newnode;

	return (1);
}
