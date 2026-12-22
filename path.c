#include "shell.h"

/**
 * get_path_value - Finds the value of PATH in the environment
 *
 * Return: Pointer to the value of PATH, or NULL if PATH is not set
 */
char *get_path_value(void)
{
	int i;

	for (i = 0; environ != NULL && environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
	}
	return (NULL);
}

/**
 * check_file - Checks if a path can be executed
 * @path: Path to check
 *
 * Return: 0 if executable, 126 if it exists but cannot be executed,
 * 127 if it does not exist
 */
int check_file(const char *path)
{
	struct stat st;

	if (stat(path, &st) == -1)
		return (127);
	if (S_ISREG(st.st_mode) && access(path, X_OK) == 0)
		return (0);
	return (126);
}

/**
 * join_path - Builds the string "dir/cmd"
 * @dir: Directory (not necessarily null-terminated at dir_len)
 * @dir_len: Length of the directory name, 0 means current directory
 * @cmd: Command name
 *
 * Return: Newly allocated string, or NULL on failure
 */
char *join_path(const char *dir, size_t dir_len, const char *cmd)
{
	char *full;

	if (dir_len == 0)
	{
		dir = ".";
		dir_len = 1;
	}
	full = malloc(dir_len + strlen(cmd) + 2);
	if (full == NULL)
		return (NULL);
	memcpy(full, dir, dir_len);
	full[dir_len] = '/';
	strcpy(full + dir_len + 1, cmd);
	return (full);
}

/**
 * search_path - Looks for a command in each directory of PATH
 * @cmd: Command name without any slash
 * @status: Set to 0 if found, 126 if not executable, 127 if not found
 *
 * Return: Newly allocated full path, or NULL if there is none
 */
char *search_path(const char *cmd, int *status)
{
	char *dir = get_path_value(), *full;
	size_t len;
	int check;

	*status = 127;
	while (dir != NULL)
	{
		len = strcspn(dir, ":");
		full = join_path(dir, len, cmd);
		if (full == NULL)
			return (NULL);
		check = check_file(full);
		if (check == 0)
		{
			*status = 0;
			return (full);
		}
		if (check == 126)
			*status = 126;
		free(full);
		dir = dir[len] == ':' ? dir + len + 1 : NULL;
	}
	return (NULL);
}

/**
 * find_command - Finds the file to execute for a command
 * @cmd: Command as typed by the user
 * @status: Set to 0 if found, 126 if not executable, 127 if not found
 *
 * Return: Newly allocated path, or NULL if it cannot be executed
 */
char *find_command(const char *cmd, int *status)
{
	char *copy;

	if (strchr(cmd, '/') == NULL)
		return (search_path(cmd, status));
	*status = check_file(cmd);
	if (*status != 0)
		return (NULL);
	copy = malloc(strlen(cmd) + 1);
	if (copy == NULL)
	{
		*status = 127;
		return (NULL);
	}
	return (strcpy(copy, cmd));
}
