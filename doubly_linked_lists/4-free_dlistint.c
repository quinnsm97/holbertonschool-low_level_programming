#include "lists.h"

/**
* free_dlistint - frees a dlistint_t list
* @head: pointer to head node of the list
*/

void free_dlistint(dlistint_t *head)
{
	dlistint_t *current = head;
	dlistint_t *nextnode;

	if (current == NULL)
	{
		return;
	}

	while (current != NULL)
	{
		nextnode = current->next;
		free(current);
		current = nextnode;
	}
}
