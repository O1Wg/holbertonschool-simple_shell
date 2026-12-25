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
 * read_line - shows the prompt and reads one line
 * @line: address of the input buffer
 * @size: address of the buffer size
 * @name: name of our shell
 *
 * Return: 1 on success, 0 at end of input, -1 on error
 */
static int read_line(char **line, size_t *size, char *name)
{
	if (isatty(STDIN_FILENO) &&
	    write(STDOUT_FILENO, "#cisfun$ ", 9) != 9)
		return (-1);
	errno = 0;
	if (getline(line, size, stdin) != -1)
		return (1);
	if (errno == 0)
		return (0);
	perror(name);
	return (-1);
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
	int status = 0, count = 0, got;

	(void)argc;
	while (1)
	{
		got = read_line(&line, &size, argv[0]);
		if (got <= 0)
		{
			if (got == -1)
				status = 1;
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
		if (args[0] != NULL && strcmp(args[0], "exit") == 0)
		{
			free(args);
			break;
		}
		if (args[0] != NULL && strcmp(args[0], "env") == 0)
			status = print_env();
		else if (args[0] != NULL)
			status = run_command(args, argv[0], line, count);
		 free(args);
	}
	free(line);
	return (status);
}
