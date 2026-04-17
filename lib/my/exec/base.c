/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

int with_echo(shell_t *shell, size_t size)
{
    int a = 0;

    while (getline(&shell->begin, &size, stdin) != EOF) {
        if (my_strcmp(shell->begin, "exit\n") == 0) {
            free(shell->begin);
            return 0;
        }
        a = compare(shell);
    }
    return a;
}

static void call_exec_pipe(command_t *command, shell_t *shell)
{
    if (command) {
        exec_pipe(command, shell->env);
        free(command);
    }
}

static int basic_loop(shell_t *shell, size_t size)
{
    command_t *command;

    while (1) {
        my_putstr("$> ");
        if (getline(&shell->begin, &size, stdin) == -1)
            return 0;
        if (my_strcmp(shell->begin, "exit\n") == 0) {
            free(shell->begin);
            return 0;
        }
        if (shell->begin[0] == '\n')
            continue;
        if (my_strchr(shell->begin, '|')) {
            command = parse_pipe(shell->begin);
            call_exec_pipe(command, shell);
        } else
            compare(shell);
    }
    return 0;
}

int base(shell_t *shell)
{
    size_t size = 0;
    int a = 0;

    add_env(shell, "NLSPATH", "/usr/share/locale/%L/LC_MESSAGES/%N.cat:/usr/share/locale/%l/LC_MESSAGES/%N.cat");
    if (!isatty(0)) {
        a = with_echo(shell, size);
        return a;
    }
    a = basic_loop(shell, size);
    return a;
}
