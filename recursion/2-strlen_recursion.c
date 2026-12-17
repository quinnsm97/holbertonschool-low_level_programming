#include "main.h"

/**
* _strlen_recursion - returns the length of a string
* @s: string of which the length to be returned
*
* Return: int, length of the string
*/

int _strlen_recursion(char *s)
{
	int length = 0;

	if (*s == '\0')
	{
		return (0);
	}

	length++;
	length += _strlen_recursion(s + 1);

	return (length);
}
