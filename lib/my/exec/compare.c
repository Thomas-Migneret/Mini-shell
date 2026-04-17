/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

int my_strcmp(char *str1, char *str2)
{
    int i = 0;

    if (str1 == NULL || str2 == NULL)
        return 1;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i])
            return (str1[i] - str2[i]);
        i++;
    }
    return (str1[i] - str2[i]);
}

int compare(shell_t *shell)
{
    int a = 0;

    if (my_strcmp(shell->begin, "exit\n") == 0)
        return 0;
    a = exec(shell);
    return a;
}
