#include "shell.h"

/**
 * run_child - replaces the child process with the command
 * @path: full path of the command
 * @args: command and arguments
 * @name: name of our shell
 * @line: input buffer
 */
static void run_child(char *path, char **args, char *name, char *line)
{
	int error;

	execve(path, args, environ);
	error = errno;
	perror(name);
	free(path);
	free(args);
	free(line);
	_exit(error == ENOENT ? 127 : 126);
}

/**
 * run_command - gives the shell a command to run
 * @args: command and arguments
 * @name: name of our shell
 * @line: input buffer
 *
 * Return: command status
 */
int run_command(char **args, char *name, char *line)
{
	pid_t pid;
	int status, error;

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}
	if (pid == 0)
	{
		execve(args[0], args, environ);
		error = errno;
		perror(name);
		free(args);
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
