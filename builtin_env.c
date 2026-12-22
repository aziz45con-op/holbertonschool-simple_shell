#include "shell.h"

/**
 * print_env - Prints the current environment variables
 * Return: 0 on success, -1 on failure
 */
int print_env(void)
{
	unsigned int i = 0;
	size_t len;

	if (!environ)
		return (-1);
	while (environ[i])
	{
		len = strlen(environ[i]);
		if (write(STDOUT_FILENO, environ[i], len) == -1 ||
		    write(STDOUT_FILENO, "\n", 1) == -1)
			return (-1);
		i++;
	}
	return (0);
}
