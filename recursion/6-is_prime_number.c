#include "main.h"

/**
* find_prime - finds out if a number is prime or not
* @n: number to evaluate
* @candidate: number to check if n is divisible by
*
* Return: 1 if n is prime else 0
*/

int find_prime(int n, int candidate)
{
		if (n <= 1 || (n > 2 && n % 2 == 0))
	{
		return (0);
	}

	if (candidate < n)
	{
		if (n % candidate != 0)
		{
			return (find_prime(n, candidate + 1));
		}
		return (0);
	}

	return (1);
}

/**
* is_prime_number - calculates whether an integer is a prime number or not
* @n: integer to evaluate
*
* Return: 1 if n is prime else 0
*/

int is_prime_number(int n)
{
	return (find_prime(n, 2));
}
