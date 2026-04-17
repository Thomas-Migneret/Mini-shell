/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

int is_nbr(char a)
{
    if (a > '0' && a < '9')
        return 1;
    return 0;
}

int is_alphanum(char a)
{
    if (a >= '0' && a <= '9' || a >= 'a' && a <= 'z' || a >= 'A' && a <= 'Z')
        return 0;
    return 1;
}

int verif_alphanum(char *a)
{
    for (int i = 0; a[i] != '\0'; i++) {
        if (is_alphanum(a[i]) == 1)
            return 1;
    }
    return 0;
}

char *my_strchr(char *str, char c)
{
    int i = 0;

    while (str[i]) {
        if (str[i] == c)
            return &str[i];
        i++;
    }
    return NULL;
}
