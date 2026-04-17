/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

static int addition(char *str1, char *str2)
{
    int a = 0;

    a = (my_strlen(str1) + my_strlen(str2));
    return a + 1;
}

int bin(shell_t *shell)
{
    if (my_strcmp(shell->arg[0], "cd") == 0) {
        command_cd(shell);
        return 0;
    }
    if (my_strcmp(shell->arg[0], "setenv") == 0) {
        command_setenv(shell);
        return 0;
    }
    if (my_strcmp(shell->arg[0], "unsetenv") == 0) {
        command_unsetenv(shell);
        return 0;
    }
    if (my_strcmp(shell->arg[0], "env") == 0 ||
        my_strcmp(shell->arg[0], "/usr/bin/env") == 0) {
        command_env(shell);
        return 0;
    }
    if (my_strcmp(shell->arg[0], "42") == 0) {
        printf("ca marche\n");
        exit(42);
    }
    return 1;
}

int famille(shell_t *shell)
{
    pid_t pid = fork();
    int a = 0;

    if (pid == 0) {
        if (execve(shell->command, shell->arg, shell->env) == -1) {
            my_putstr(shell->arg[0]);
            write(1, ": Commande introuvable.", 23);
            write(1, "\n", 1);
            return 1;
        }
    }
    if (pid != 0) {
        wait(NULL);
    }
    return a;
}

int exec(shell_t *shell)
{
    int i = 0;

    shell->arg = my_str_to_word_array(shell->begin);
    if (!shell->arg || !shell->arg[0])
        return 0;
    if (bin(shell) == 0)
        return 0;
    if (access(shell->arg[0], F_OK) != 0)
        shell->command = find_command(shell);
    if (!shell->command) {
        my_putstr(shell->arg[0]);
        write(1, ": Commande introuvable.", 23);
        write(1, "\n", 1);
        return 1;
    }
    i = famille(shell);
    return i;
}
