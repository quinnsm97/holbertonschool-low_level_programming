#include "lists.h"

/**
* get_dnodeint_at_index - returns the nth node of a dlistint_t linked list
* @head: pointer to head node of the list
* @index: index of the node to return
*
* Return: address of nth node or NULL if node does not exist
*/

dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int i = 0;
	dlistint_t *current = head;

	if (current == NULL)
	{
		return (NULL);
	}

	while (i != index)
	{
		if (current == NULL)
		{
			return (NULL);
		}
		current = current->next;
		i++;

	}

	return (current);
}
