#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

extern char **environ;

char **split_line(char *line);
char *get_path_env(void);
char *find_path(char *cmd);
int execute(char **args, char *prog, int count);
int execute(char **args, char *prog, int count);
void print_env(void);

#endif
