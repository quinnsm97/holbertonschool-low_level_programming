#include "main.h"

/**
* factorial - returns the factorial of a given number
* @n: number to find factorial for
*
* Return: factorial of the given number
*/

int factorial(int n)
{
	int f;

	if (n == 0)
	{
		return (1);
	}

	if (n < 0)
	{
		return (-1);
	}

	f = n * factorial(n - 1);

	return (f);
}
