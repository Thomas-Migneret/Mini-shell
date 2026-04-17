/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

void command_env(shell_t *shell)
{
    for (int nb = 0; shell->env[nb] != NULL; nb++) {
        my_putstr(shell->env[nb]);
        write(1, "\n", 1);
    }
}
