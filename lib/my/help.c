/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../my.h"

void no_contact(void)
{
    my_putstr("=============================\n");
    my_putstr("=     Command no found.     =\n");
    my_putstr("= -help -> show all command =\n");
    my_putstr("=============================\n");
}

void help(void)
{
    my_putstr("=============================\n");
    my_putstr("= -help -> show all command =\n");
    my_putstr("=            ->             =\n");
    my_putstr("=            ->             =\n");
    my_putstr("=            ->             =\n");
    my_putstr("=============================\n");
}

void helping(void)
{
    my_putstr("=============================\n");
    my_putstr("=        Mini-shell1        =\n");
    my_putstr("=   ./mysh whith no args    =\n");
    my_putstr("=============================\n");
}

void print_txt(void)
{
    my_putstr("setenv: The variable name must ");
    my_putstr("contain only alphanumeric characters.\n");
}
