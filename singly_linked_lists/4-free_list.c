#include "lists.h"

/**
  * free_list - frees a list_t list
  * @head: head of the list
  */

void free_list(list_t *head)
{
	list_t *current = head;
	list_t *nextNode;

	if (current == NULL)
	{
		return;
	}

	while (current != NULL)
	{
		nextNode = current->next;
		free(current->str);
		free(current);
		current = nextNode;
	}
}
