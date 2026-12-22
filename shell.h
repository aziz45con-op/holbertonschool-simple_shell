#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_ARGS 1024

extern char **environ;

/* simple_shell.c */
int execute_cmd(char *path, char **args, char *prog_name);
int run_cmd(char **args, char *prog_name, unsigned int line_no);
int parse_line(char *line, char **args);

/* path.c */
char *get_path_value(void);
int check_file(const char *path);
char *join_path(const char *dir, size_t dir_len, const char *cmd);
char *search_path(const char *cmd, int *status);
char *find_command(const char *cmd, int *status);

int print_env(void);
#endif /* SHELL_H */
