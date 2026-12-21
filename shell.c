#include "shell.h"

/**
 * split_line - splits a line into an array of words
 * @line: the line to split
 *
 * Return: a NULL-terminated array of words, or NULL on failure
 */
char **split_line(char *line)
{
	char **args, *token;
	int i = 0;

	args = malloc(sizeof(char *) * (strlen(line) / 2 + 2));
	if (args == NULL)
		return (NULL);
	token = strtok(line, " \t\r\n");
	while (token != NULL)
	{
		args[i++] = token;
		token = strtok(NULL, " \t\r\n");
	}
	args[i] = NULL;
	return (args);
}

/**
 * get_path_env - looks for the PATH variable in the environment
 *
 * Return: the value of PATH, or NULL if it is not set
 */
char *get_path_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
	}
	return (NULL);
}

/**
 * find_path - finds the full path of a command
 * @cmd: the command name
 *
 * Return: a newly allocated path, or NULL if not found
 */
char *find_path(char *cmd)
{
	char *env, *copy, *dir, *full;

	if (strchr(cmd, '/') != NULL)
		return (access(cmd, X_OK) == 0 ? strdup(cmd) : NULL);
	env = get_path_env();
	if (env == NULL)
		return (NULL);
	copy = strdup(env);
	if (copy == NULL)
		return (NULL);
	for (dir = strtok(copy, ":"); dir != NULL; dir = strtok(NULL, ":"))
	{
		full = malloc(strlen(dir) + strlen(cmd) + 2);
		if (full == NULL)
			break;
		sprintf(full, "%s/%s", dir, cmd);
		if (access(full, X_OK) == 0)
		{
			free(copy);
			return (full);
		}
		free(full);
	}
	free(copy);
	return (NULL);
}

/**
 * execute - runs a command in a child process
 * @args: the command and its arguments
 * @prog: the name of the shell (argv[0])
 * @count: the number of the current line
 *
 * Return: the exit status of the command
 */
int execute(char **args, char *prog, int count)
{
	char *path;
	pid_t pid;
	int status = 0;

	path = find_path(args[0]);
	if (path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n", prog, count, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		free(path);
		return (1);
	}
	if (pid == 0)
	{
		execve(path, args, environ);
		perror(prog);
		_exit(126);
	}
	waitpid(pid, &status, 0);
	free(path);
	return (WIFEXITED(status) ? WEXITSTATUS(status) : 1);
}
