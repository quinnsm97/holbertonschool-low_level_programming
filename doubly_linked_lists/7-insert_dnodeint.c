#include "lists.h"

/**
* insert_dnodeint_at_index - inserts a new node at a given position in a list
* @h: pointer to head node of the list
* @idx: index of the list to insert new node
* @n: data of new node
*
* Return: pointer to new node or NULL if not possible
*/

dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	unsigned int i = 0;
	dlistint_t *current = *h;
	dlistint_t *newnode = malloc(sizeof(dlistint_t));
	dlistint_t *prevnode;

	if (newnode == NULL || current == NULL)
	{
		return (NULL);
	}

	while (i < idx)
	{
		prevnode = current->prev;
		current = current->next;
		i++;
	}

	newnode = current;
	newnode->prev = prevnode;
	newnode->n = n;

	return (newnode);
}
