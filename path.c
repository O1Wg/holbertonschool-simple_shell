#include "shell.h"

/**
 * get_path - finds the value of PATH in environ
 *
 * Return: pointer to the value, or NULL if PATH is not set
 */
static char *get_path(void)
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
 * is_program - checks for an executable regular file
 * @file: path to check
 *
 * Return: 1 if it can be run, 0 otherwise
 */
static int is_program(char *file)
{
	struct stat st;

	return (stat(file, &st) == 0 && S_ISREG(st.st_mode) &&
			(st.st_mode & 0111) !=0);
}

/**
 * find_command - finds the full path of a command
 * @cmd: command name
 *
 * Return: allocated path, or NULL if not found
 */
char *find_command(char *cmd)
{
	struct stat st;
	char *dir = get_path(), *full;
	size_t len;

	if (strchr(cmd, '/') != NULL)
		return (stat(cmd, &st) == 0 ? strdup(cmd) : NULL);
	if (dir == NULL || *dir == '\0')
		return (NULL);
	while (1)
	{
		len = strcspn(dir, ":");
		full = malloc(len + strlen(cmd) + 3);
		if (full == NULL)
			return (NULL);
		if (len == 0)
			sprintf(full, "./%s", cmd);
		else
			sprintf(full, "%.*s/%s", (int)len, dir, cmd);
		if (is_program(full))
			return (full);
		free(full);
		if (dir[len] == '\0')
			return (NULL);
		dir += len + 1;
	}
}
