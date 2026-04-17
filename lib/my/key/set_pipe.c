/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

static void skip_space(char *str, int *i)
{
    while (str[*i] == ' ' || str[*i] == '\t')
        (*i)++;
}

static char *word(char *str, int *i)
{
    int nb = *i;
    int len = 0;
    char *word;

    while (str[*i] && str[*i] != ' ' && str[*i] != '\t' &&
        str[*i] != '|' && str[*i] != '\n') {
        (*i)++;
        len++;
    }
    word = malloc(len + 1);
    if (!word)
        return NULL;
    for (int j = 0; j < len; j++)
        word[j] = str[nb + j];
    word[len] = '\0';
    return word;
}

static void fill_args(char *str, int *i, char **arg, int *nb)
{
    while (str[*i] && str[*i] != '|' && str[*i] != '\n') {
        skip_space(str, i);
        if (!str[*i] || str[*i] == '|' || str[*i] == '\n')
            break;
        arg[*nb] = word(str, i);
        (*nb)++;
    }
}

static command_t *alloc_cmd(char **arg, int nb)
{
    command_t *cmd = malloc(sizeof(command_t));

    if (!cmd)
        return NULL;
    cmd->args = malloc(sizeof(char *) * (nb + 1));
    if (!cmd->args) {
        free(cmd);
        return NULL;
    }
    for (int x = 0; x < nb; x++)
        cmd->args[x] = arg[x];
    cmd->args[nb] = NULL;
    cmd->next = NULL;
    return cmd;
}

command_t *create_command(char *str, int *i)
{
    char *arg[100];
    int nb = 0;

    fill_args(str, i, arg, &nb);
    if (nb == 0)
        return NULL;
    return alloc_cmd(arg, nb);
}

static void link_cmd(command_t **first, command_t **current, command_t *cmd)
{
    if (!*first) {
        *first = cmd;
        *current = cmd;
    } else {
        (*current)->next = cmd;
        *current = cmd;
    }
}

command_t *parse_pipe(char *str)
{
    int i = 0;
    command_t *command;
    command_t *first = NULL;
    command_t *current = NULL;

    while (str[i] && str[i] != '\n') {
        skip_space(str, &i);
        if (!str[i] || str[i] == '\n')
            break;
        command = create_command(str, &i);
        if (!command)
            break;
        link_cmd(&first, &current, command);
        skip_space(str, &i);
        if (str[i] == '|')
            i++;
    }
    return first;
}
