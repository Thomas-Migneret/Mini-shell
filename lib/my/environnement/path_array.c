/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

static int count_path(char *value)
{
    int i = 0;
    int count = 1;

    if (!value || value[0] == '\0')
        return 0;
    while (value[i]) {
        if (value[i] == ':')
            count++;
        i++;
    }
    return count;
}

static int len_path(char *str, int a)
{
    int nb = 0;

    while (str[a] && str[a] != ':') {
        a++;
        nb++;
    }
    return nb;
}

static char *recup_path(char *str, int a, int len)
{
    char *path = malloc(sizeof(char) * (len + 1));
    int i = 0;

    if (!path)
        return NULL;
    while (i < len) {
        path[i] = str[a];
        a++;
        i++;
    }
    path[i] = '\0';
    return path;
}

char *path_cmp(shell_t *shell, char *line)
{
    int nb = 0;

    while (shell->env[nb]) {
        if (my_strncmp(shell->env[nb], "PATH=", 5) == 0) {
            line = shell->env[nb];
            break;
        }
        nb++;
    }
    if (!line)
        return NULL;
    return line;
}

static void fill_paths(char *value, char **path)
{
    int i = 0;
    int j = 0;
    int len = 0;

    while (value[i]) {
        len = len_path(value, i);
        path[j] = recup_path(value, i, len);
        j++;
        i += len;
        if (value[i] == ':')
            i++;
    }
    path[j] = NULL;
}

char **path_array(shell_t *shell)
{
    char **path;
    char *line = NULL;
    char *value;

    line = path_cmp(shell, line);
    if (!line)
        return NULL;
    value = line + 5;
    path = malloc(sizeof(char *) * (count_path(value) + 1));
    if (!path)
        return NULL;
    fill_paths(value, path);
    return path;
}
