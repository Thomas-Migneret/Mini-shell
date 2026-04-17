/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

static char *find_command_path(char **env, char *cmd)
{
    shell_t tmp;
    char *result;

    tmp.env = env;
    tmp.arg = malloc(sizeof(char *) * 2);
    tmp.arg[0] = cmd;
    tmp.arg[1] = NULL;
    result = find_command(&tmp);
    free(tmp.arg);
    return result;
}

static void exec_builtin(command_t *cmd, char **env)
{
    shell_t tmp;

    tmp.arg = cmd->args;
    tmp.env = env;
    if (my_strcmp(cmd->args[0], "cd") == 0)
        command_cd(&tmp);
    if (my_strcmp(cmd->args[0], "setenv") == 0)
        command_setenv(&tmp);
    if (my_strcmp(cmd->args[0], "unsetenv") == 0)
        command_unsetenv(&tmp);
    if (my_strcmp(cmd->args[0], "env") == 0)
        command_env(&tmp);
    exit(0);
}

static int is_builtin(char *cmd)
{
    if (my_strcmp(cmd, "cd") == 0)
        return 1;
    if (my_strcmp(cmd, "setenv") == 0)
        return 1;
    if (my_strcmp(cmd, "unsetenv") == 0)
        return 1;
    if (my_strcmp(cmd, "env") == 0)
        return 1;
    return 0;
}

static int count_cmd(command_t *cmd)
{
    int count = 0;

    while (cmd) {
        count++;
        cmd = cmd->next;
    }
    return count;
}

static void verif_pipes(int nb, int pipes[nb - 1][2])
{
    for (int i = 0; i < (nb - 1); i++) {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }
    for (int i = 0; i < nb; i++)
        wait(NULL);
}

static int run_command(command_t *cmd, char **env)
{
    char *path;

    if (is_builtin(cmd->args[0])) {
        exec_builtin(cmd, env);
        return 0;
    }
    path = find_command_path(env, cmd->args[0]);
    if (!path) {
        my_putstr(cmd->args[0]);
        my_putstr(": Command not found.\n");
        exit(1);
    }
    execve(path, cmd->args, env);
    exit(0);
}

static void verif_pid(int nb, int pipes[nb - 1][2], int id)
{
    if (id > 0)
        dup2(pipes[id - 1][0], 0);
    if (id < nb - 1)
        dup2(pipes[id][1], 1);
    for (int i = 0; i < (nb - 1); i++) {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }
}

void exec_pipe(command_t *command, char **env)
{
    int nb = count_cmd(command);
    int pipes[nb - 1][2];
    pid_t pid;
    command_t *current = command;
    int id = 0;

    for (int i = 0; i < (nb - 1); i++)
        pipe(pipes[i]);
    while (current) {
        pid = fork();
        if (pid == 0) {
            verif_pid(nb, pipes, id);
            run_command(current, env);
        }
        current = current->next;
        id++;
    }
    verif_pipes(nb, pipes);
}
