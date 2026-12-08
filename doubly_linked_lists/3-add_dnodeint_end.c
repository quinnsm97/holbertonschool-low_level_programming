#include "lists.h"

/**
* add_dnodeint_end - adds a new node at the end of a dlistint_t list
* @head: pointer to head node of list
* @n: int to to be added as data
*
* Return: address of the new element or NULL if failed
*/

dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *newnode = malloc(sizeof(dlistint_t));
	dlistint_t *current = *head;

	if (newnode == NULL)
	{
		return (NULL);
	}

	if (*head == NULL)
	{
		*head = newnode;
	} else
	{
		while (current->next != NULL)
		{
			current = current->next;
		}
		current->next = newnode;
	}
	newnode->n = n;
	newnode->prev = current;
	newnode->next = NULL;

	return (newnode);
}
