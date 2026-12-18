#include "main.h"

/**
* find_sqrt - takes an int and a candidate to calculate the square root
* @n: number to find the square root of
* @candidate: number to multiply by itself in order to find square root of n
*
* Return: square root of n or -1 if unsuccessful
*/

int find_sqrt(int n, int candidate)
{
	if (n == 0)
	{
		return (0);
	}

	if (candidate * candidate == n)
	{
		return (candidate);
	}

	if (candidate * candidate > n)
	{
		return (-1);
	}

	return (find_sqrt(n, candidate + 1));
}

/**
* _sqrt_recursion - returns the natural square root of a number
* @n: number to find the square root of
*
* Return: square root of n or -1 if no natural square root
*/

int _sqrt_recursion(int n)
{
	if (n < 0)
	{
		return (-1);
	}

	{
		return (find_sqrt(n, 1));
	}
}
