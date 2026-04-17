/*
** EPITECH PROJECT, 2025
** my_files.c
** File description:
** my_files
*/

#include <stdbool.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#ifndef MY_H
    #define MY_H
typedef struct shell_s {
    char *begin;
    char *command;
    char *suite;
    char **arg;
    char **env;
    char **path;
} shell_t;
typedef enum redir_type_s {
    REDIR_NONE,
    REDIR_OUT,
    REDIR_IN,
    REDIR_APPEND
} redir_type_t;
typedef struct redir_s {
    redir_type_t type;
    char *file;
    struct redir_s *next;
} redir_t;
typedef struct command_s {
    char **args;
    redir_t *redirs;
    struct command_s *next;
} command_t;
typedef struct pipe_s {
    command_t *commands;
    struct pipe_s *next;
} pipe_t;
command_t *parse_pipe(char *str);
int bin(shell_t *shell);
void exec_pipe(command_t *command, char **env);
char *my_strchr(char *str, char c);
char **copy_env(char **env);
char **path_array(shell_t *shell);
char *find_command(shell_t *shell);
char **my_str_to_word_array(char *str);
int my_strcmp(char *str1, char *str2);
int my_strncmp(char *s1, char *s2, unsigned int n);
void helping(void);
int main(int argc, char **argv, char **env);
char *my_strcat(char *str1, char *str2);
void my_putchar(char c);
int my_putstr(char *str);
int my_strlen(char *str);
void my_putnbr(int nb);
int is_nbr(char a);
int is_alphanum(char a);
int verif_alphanum(char *a);
void sort_env(shell_t *shell);
void update_env(shell_t *shell, int i, char *name, char *value);
void add_env(shell_t *shell, char *name, char *value);
void help(void);
void no_contact(void);
int base(shell_t *shell);
void command_cd(shell_t *shell);
void command_env(shell_t *shell);
void print_txt(void);
int search_env(char **env, char *name);
void command_setenv(shell_t *shell);
void command_unsetenv(shell_t *shell);
int exec(shell_t *shell);
int compare(shell_t *shell);

#endif /* MY_H */
