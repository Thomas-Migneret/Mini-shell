/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

static char *build_full_path(char *dir, char *cmd)
{
    int len = my_strlen(dir) + my_strlen(cmd) + 2;
    char *full = malloc(sizeof(char) * len);
    int i = 0;
    int j = 0;

    if (!full)
        return NULL;
    while (dir[i]) {
        full[i] = dir[i];
        i++;
    }
    full[i] = '/';
    i++;
    while (cmd[j]) {
        full[i] = cmd[j];
        i++;
        j++;
    }
    full[i] = '\0';
    return full;
}

void my_free(char **path)
{
    for (int a = 0; path[a]; a++)
        free(path[a]);
}

char *find_command2(shell_t *shell, char **path, char *full, int i)
{
    if (!path)
        return NULL;
    while (path[i]) {
        full = build_full_path(path[i], shell->arg[0]);
        if (!full) {
            i++;
            continue;
        }
        if (access(full, X_OK) == 0) {
            my_free(path);
            free(path);
            return full;
        }
        free(full);
        i++;
    }
    for (int nb = 0; path[nb]; nb++)
        free(path[nb]);
    free(path);
    return NULL;
}

char *find_command(shell_t *shell)
{
    char **path = path_array(shell);
    char *full;
    int i = 0;

    full = find_command2(shell, path, full, i);
    return full;
}
