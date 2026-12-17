#include "main.h"

/**
* _pow_recursion - returns x raised to the power of y
* @x: first int to be raised
* @y: second int to be the power
*
* Return: x raised to the power of y
*/

int _pow_recursion(int x, int y)
{
	int r;

	if (y < 0)
	{
		return (-1);
	}

	if (y == 0)
	{
		return (1);
	}

	r = x * _pow_recursion(x, (y - 1));

	return (r);
}
