#include "lists.h"

/**
  * add_node_end - adds a new node at the end of a list_t list
  * @head: pointer to head node of list
  * @str: data of new node
  *
  * Return: the address of the new element or NULL if failed
  */


list_t *add_node_end(list_t **head, const char *str)
{
	char *new_str;
	list_t *new_node = malloc(sizeof(list_t));
	list_t *current = *head;
	int new_len = 0;

	if (new_node == NULL)
	{
		return (NULL);
	}

	new_str = strdup(str);

	if (new_str == NULL)
	{
		free(new_node);
		return (NULL);
	}

	new_node->str = new_str;
	while (new_node->str[new_len] != '\0')
	{
		new_len++;
	}

	new_node->len = new_len;

	if (*head == NULL)
	{
		*head = new_node;
	} else
	{
		while (current->next != NULL)
		{
			current = current->next;
		}
		current->next = new_node;
	}
	new_node->next = NULL;

	return (new_node);
}
