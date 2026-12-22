#include "shell.h"

/**
 * execute_cmd - Forks a child process and executes a command
 * @path: Full path of the file to execute
 * @args: Null-terminated array of command and arguments
 * @prog_name: Name of the shell program (argv[0]) for error messages
 *
 * Return: Exit status of the command
 */
int execute_cmd(char *path, char **args, char *prog_name)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		return (EXIT_FAILURE);
	}
	if (pid == 0)
	{
		execve(path, args, environ);
		perror(prog_name);
		_exit(126);
	}
	if (waitpid(pid, &status, 0) == -1)
	{
		perror(prog_name);
		return (EXIT_FAILURE);
	}
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (WEXITSTATUS(status));
}

/**
 * run_cmd - Finds a command and runs it, fork is only called if it exists
 * @args: Null-terminated array of command and arguments
 * @prog_name: Name of the shell program (argv[0]) for error messages
 * @line_no: Number of the current input line
 *
 * Return: Exit status of the command, 126 or 127 if it cannot be run
 */
int run_cmd(char **args, char *prog_name, unsigned int line_no)
{
	char *path;
	int status;

	if (args[0] != NULL && strcmp(args[0], "env") == 0)
		return (print_env() == -1 ? 1 : 0);

	path = find_command(args[0], &status);
	if (path == NULL)
	{
		fprintf(stderr, "%s: %u: %s: %s\n", prog_name, line_no, args[0],
			status == 126 ? "Permission denied" : "not found");
		return (strchr(args[0], '/') == NULL ? 127 : status);
	}
	status = execute_cmd(path, args, prog_name);
	free(path);
	return (status);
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
	while (token != NULL && i < MAX_ARGS - 1)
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
 * Return: Exit status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	size_t len = 0;
	ssize_t nread;
	char *args[MAX_ARGS];
	unsigned int line_no = 0;
	int status = 0;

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

		line_no++;
		if (parse_line(line, args) == 0)
			continue;
		if (strcmp(args[0], "exit") == 0)
			break;

		status = run_cmd(args, argv[0], line_no);
	}

	free(line);
	return (status);
}
