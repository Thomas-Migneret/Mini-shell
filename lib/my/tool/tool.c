/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

void my_putchar(char c)
{
    write(1, &c, 1);
}

int my_putstr(char *str)
{
    int e = 0;

    while (str[e] != '\0') {
        my_putchar(str[e]);
        e++;
    }
    return e;
}

void my_putnbr(int nb)
{
    if (nb < 0) {
        my_putchar('-');
        nb = -nb;
    }
    if (nb >= 10)
        my_putnbr(nb / 10);
    my_putchar(nb % 10 + '0');
}

int my_strlen(char *str)
{
    int nb = 0;

    while (str[nb] != '\0') {
        nb++;
    }
    return nb;
}

char *my_strcat(char *str1, char *str2)
{
    int i = 0;
    int j = 0;

    str1 = malloc(sizeof(char *) * (my_strlen(str1) + my_strlen(str2)) + 1);
    while (str1[i] != '\0')
        i++;
    while (str2[j] != '\0') {
        str1[i] = str2[j];
        i++;
        j++;
    }
    str1[i] = '\0';
    return str1;
}
