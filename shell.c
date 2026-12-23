#include "shell.h"

/**
 * run_command - gives the shell a command to run
 * @command: path to the program
 * @name: name of our shell
 * @line: input buffer
 *
 * Return: status of the command
 */
int run_command(char *command, char *name, char *line)
{
	pid_t pid;
	int status, error;
	char *args[2];

	args[0] = command;
	args[1] = NULL;
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}
	if (pid == 0)
	{
		execve(command, args, environ);
		error = errno;
		perror(name);
		free(line);
		_exit(error == ENOENT || error == ENOTDIR ? 127 : 126);
	}
	while (waitpid(pid, &status, 0) == -1)
	{
		if (errno != EINTR)
		{
			perror(name);
			return (1);
		}
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}
