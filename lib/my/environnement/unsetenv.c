/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

static int loop(char **array)
{
    int old_array_size = 0;

    while (array[old_array_size])
        old_array_size++;
    return old_array_size;
}

static void copy_array(char **array, char **new_array, int i, int size)
{
    int x = 0;
    int y = 0;

    while (x < size) {
        if (x == i) {
            x++;
            continue;
        }
        new_array[y] = array[x];
        y++;
        x++;
    }
    new_array[y] = NULL;
}

char **dupli_array(char **array, int i)
{
    char **new_array;
    int old_array_size = 0;

    old_array_size = loop(array);
    new_array = malloc(sizeof(char *) * old_array_size);
    if (!new_array)
        return NULL;
    free(array[i]);
    copy_array(array, new_array, i, old_array_size);
    free(array);
    return new_array;
}

void command_unsetenv(shell_t *shell)
{
    int i = 0;

    if (shell->arg[1] == NULL) {
        my_putstr("unsetenv: Too few arguments.\n");
        return;
    }
    i = search_env(shell->env, shell->arg[1]);
    if (i == -1)
        return;
    shell->env = dupli_array(shell->env, i);
}
