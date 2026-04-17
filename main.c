/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "my.h"

static char *my_strdup(char *src)
{
    int i = 0;
    char *dest;

    dest = malloc(sizeof*dest * my_strlen(src) + 1);
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return dest;
}

char **copy_env(char **env)
{
    int nb = 0;
    int i = 0;
    char **new_env;

    while (env[nb])
        nb++;
    new_env = malloc(sizeof(char *) * (nb + 1));
    if (!new_env)
        return NULL;
    while (i < nb) {
        new_env[i] = my_strdup(env[i]);
        if (!new_env[i])
            return NULL;
        i++;
    }
    new_env[i] = NULL;
    return new_env;
}

int main(int argc, char **argv, char **env)
{
    shell_t *shell = malloc(sizeof(shell_t));
    int a = 0;

    if (argc == 1) {
        shell->env = copy_env(env);
        if (!shell->env) {
            free(shell);
            return 84;
        }
        a = base(shell);
    }
    if (argc > 1) {
        helping();
        free(shell);
        return 84;
    }
    free(shell);
    return a;
}
