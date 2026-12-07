#include "lists.h"

/**
* print_dlistint - prints all the elements of a dlistint_t list
* @h: pointer to head node of list
*
* Return: The number of nodes
 */

 size_t dlistint_len(const dlistint_t *h)
{
	const dlistint_t *current = h;
	int elcount = 0;

	while (current != NULL)
	{
		elcount++;
		current = current->next;
	}

	return (elcount);
}
