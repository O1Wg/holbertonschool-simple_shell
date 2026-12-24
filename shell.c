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
 * @count: number of the current input line
 *
 * Return: command status
 */
int run_command(char **args, char *name, char *line, int count)
{
	pid_t pid;
	int status;
	char *path;

	path = find_command(args[0]);
	if (path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n",
			name, count, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(path);
		return (1);
	}
	if (pid == 0)
		run_child(path, args, name, line);
	free(path);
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
