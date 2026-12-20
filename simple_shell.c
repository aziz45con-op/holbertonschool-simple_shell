#include "shell.h"

/**
 * execute_cmd - Forks a child process and executes a command
 * @args: Null-terminated array of command and arguments
 * @prog_name: Name of the shell program (argv[0]) for error messages
 *
 * Return: Nothing
 */
void execute_cmd(char **args, char *prog_name)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		return;
	}
	if (pid == 0)
	{
		if (execve(args[0], args, environ) == -1)
		{
			perror(prog_name);
			exit(EXIT_FAILURE);
		}
	}
	else
	{
		wait(&status);
	}
}

/**
 * parse_line - Splits a command line into tokens (ignoring spaces/tabs)
 * @line: Input line string
 * @args: Array to store pointers to tokens
 *
 * Return: Number of tokens found
 */
int parse_line(char *line, char **args)
{
	int i = 0;
	char *token;

	token = strtok(line, " \t\r\n");
	while (token != NULL && i < 1023)
	{
		args[i++] = token;
		token = strtok(NULL, " \t\r\n");
	}
	args[i] = NULL;
	return (i);
}

/**
 * main - Simple UNIX command line interpreter
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: Always 0 on success
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	size_t len = 0;
	ssize_t nread;
	char *args[1024];

	(void)argc;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "#cisfun$ ", 9);

		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			break;
		}

		if (parse_line(line, args) == 0)
			continue;

		execute_cmd(args, argv[0]);
	}

	free(line);
	return (0);
}
