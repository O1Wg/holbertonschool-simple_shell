#include "shell.h"

/**
 * main - keeps our shell running
 * @argc: argument count
 * @argv: argument list
 *
 * Return: last command status
 */
int main(int argc, char **argv)
{
	char *line = NULL, *command;
	size_t size = 0;
	int status = 0;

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
		command = strtok(line, " \t\r\n");
		if (command != NULL)
			status = run_command(command, argv[0], line);
	}
	free(line);
	return (status);
}
