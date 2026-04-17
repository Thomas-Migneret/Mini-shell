/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

int search_env(char **env, char *name)
{
    int len = my_strlen(name);

    for (int a = 0; env[a]; a++) {
        if (my_strncmp(env[a], name, len) == 0 && env[a][len] == '=')
            return a;
    }
    return -1;
}

char *create_env(char *name, char *value)
{
    int len = my_strlen(name);
    int size_value = 0;
    int x = 0;
    char *entry;

    if (value)
        size_value = my_strlen(value);
    entry = malloc(sizeof(char) * (len + size_value + 2));
    while (name[x]) {
        entry[x] = name[x];
        x++;
    }
    entry[x] = '=';
    x++;
    for (int y = 0; value && value[y]; y++) {
        entry[x] = value[y];
        x++;
    }
    entry[x] = '\0';
    return entry;
}

void update_env(shell_t *shell, int i, char *name, char *value)
{
    free(shell->env[i]);
    shell->env[i] = create_env(name, value);
}

void add_env(shell_t *shell, char *name, char *value)
{
    int i = 0;
    int nb = 0;
    char **new_env;
    char **old_env;

    while (shell->env[nb])
        nb++;
    new_env = malloc(sizeof(char *) * (nb + 2));
    if (!new_env)
        return;
    while (i < nb) {
        new_env[i] = shell->env[i];
        i++;
    }
    new_env[i] = create_env(name, value);
    new_env[i + 1] = NULL;
    old_env = shell->env;
    shell->env = new_env;
    free(old_env);
}

static void make_setenv(shell_t *shell, int i)
{
    i = search_env(shell->env, shell->arg[1]);
    if (i == -1)
        add_env(shell, shell->arg[1], shell->arg[2]);
    else
        update_env(shell, i, shell->arg[1], shell->arg[2]);
}

static int size_array(char **array)
{
    int nb = 0;

    while (array[nb] != NULL) {
        nb++;
    }
    return nb;
}

static int verif_arg(shell_t *shell)
{
    if (is_nbr(shell->arg[1][0]) == 1) {
        my_putstr("setenv: Variable name must ");
        my_putstr("begin with a letter.\n");
        return 1;
    }
    if (size_array(shell->arg) >= 4) {
        my_putstr("setenv: Too many arguments.\n");
        return 1;
    }
    return 0;
}

void command_setenv(shell_t *shell)
{
    int i = 0;

    if (shell->arg[1] == NULL) {
        command_env(shell);
        return;
    }
    if (verif_alphanum(shell->arg[1]) == 1) {
        print_txt();
        return;
    }
    if (verif_arg(shell) == 1)
        return;
    if (shell->arg[2] == NULL) {
        i = search_env(shell->env, shell->arg[1]);
        if (i == -1)
            add_env(shell, shell->arg[1], "");
        else
            update_env(shell, i, shell->arg[1], "");
        return;
    }
    make_setenv(shell, i);
}
