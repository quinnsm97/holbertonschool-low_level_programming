#include <stdio.h>
#include <stdlib.h>

/**
  * main - adds positive numbers
  * @argc: number of command line arguments
  * @argv: array of command line arguments
  *
  * Return: always 0
  */

int main(int argc, char *argv[])
{
	int i = 1;
	int j;
	int sum = 0;

	if (argc < 2)
	{
		printf("0\n");
		return (0);
	}

	while (i < argc)
	{
		j = 0;
		while (argv[i][j] != '\0')
		{
			if (argv[i][j] < '0' || argv[i][j] > '9')
			{
				printf("Error\n");
				return (1);
			}
			j++;
		}
		i++;
	}

	i = 1;
	while (i < argc)
	{
		sum += atoi(argv[i]);
		i++;
	}

	printf("%d\n", sum);

	return (0);
}
