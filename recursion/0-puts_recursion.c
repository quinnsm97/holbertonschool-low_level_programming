#include "main.h"

/**
* _puts_recursion - prints a string followed by a new line
* @s: string to be printed
*/

void _puts_recursion(char *s)
{
	int i = 0;

		if (s[i] == '\0')
	{
		_putchar('\n');
		return;
	}

	_putchar(s[i]);
	s++;
	// if (s[i] == '\0')
	// {
	// 	_putchar('\n');
	// 	return;
	// }
	_puts_recursion(s);
}
