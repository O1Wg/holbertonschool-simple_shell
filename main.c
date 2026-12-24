#include "shell.h"

/**
 * parse_arguments - splits the line into words
 * @line: input buffer
 *
 * Return: argument array, or NULL on failure
 */
static char **parse_arguments(char *line)
{
	char **args, *p;
	size_t count = 0, i = 0;
	int in_word = 0;

	for (p = line; *p != '\0'; p++)
	{
		if (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')
			in_word = 0;
		else if (!in_word)
		{
			count++;
			in_word = 1;
		}
	}
	args = malloc((count + 1) * sizeof(*args));
	if (args == NULL)
		return (NULL);
	p = strtok(line, " \t\r\n");
	while (p != NULL)
	{
		args[i++] = p;
		p = strtok(NULL, " \t\r\n");
	}
	args[i] = NULL;
	return (args);
}

/**
 * main - keeps our shell running
 * @argc: argument count
 * @argv: argument list
 *
 * Return: last command status
 */
int main(int argc, char **argv)
{
	char *line = NULL, **args;
	size_t size = 0;
	int status = 0, count = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO) &&
		    write(STDOUT_FILENO, "#cisfun$ ", 9) != 9)
		{
			status = 1;
			break;
		}
		errno = 0;
		if (getline(&line, &size, stdin) == -1)
		{
			if (errno != 0)
			{
				perror(argv[0]);
				status = 1;
			}
			break;
		}
		count++;
		args = parse_arguments(line);
		if (args == NULL)
		{
			perror(argv[0]);
			status = 1;
			break;
		}
		if (args[0] != NULL)
			status = run_command(args, argv[0], line, count);
		free(args);
	}
	free(line);
	return (status);
}
