#include "shell.h"

/**
 * print_env - prints the current environment
 */
void print_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
		printf("%s\n", environ[i]);
}

/**
 * main - simple UNIX command interpreter
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: the exit status of the last command
 */
int main(int argc, char **argv)
{
	char *line = NULL, **args;
	size_t size = 0;
	ssize_t n = 0;
	int count = 0, status = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			printf("($) ");
			fflush(stdout);
		}
		n = getline(&line, &size, stdin);
		if (n == -1)
			break;
		count++;
		args = split_line(line);
		if (args == NULL)
			break;
		if (args[0] == NULL)
		{
			free(args);
			continue;
		}
		if (strcmp(args[0], "exit") == 0)
		{
			free(args);
			break;
		}
		if (strcmp(args[0], "env") == 0)
			print_env();
		else
			status = execute(args, argv[0], count);
		free(args);
	}
	if (n == -1 && isatty(STDIN_FILENO))
		putchar('\n');
	free(line);
		return (status);
}
