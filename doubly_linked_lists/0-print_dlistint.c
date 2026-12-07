#include "lists.h"

/**
* print_dlistint - prints all the elements of a dlistint_t list
* @h: pointer to head node of list
*
* Return: The number of nodes
 */

size_t print_dlistint(const dlistint_t *h)
{
	const dlistint_t *current = h;
	int nodecount = 0;

	while (current != NULL)
	{
		printf("%d\n", current->n);
		current = current->next;
		nodecount++;
	}

	return (nodecount);
}
