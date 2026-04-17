/*
** EPITECH PROJECT, 2025
** my_str_to_word_array
** File description:
** Transform a string into a word array
*/

#include <stdlib.h>
#include "../../../my.h"

static int is_separator(char c)
{
    return (c == ' ' || c == '\t' || c == '\n');
}

static int skip_separators(char *str, int i)
{
    while (str[i] != '\0' && is_separator(str[i]))
        i++;
    return i;
}

static int skip_word(char *str, int i)
{
    while (str[i] != '\0' && !is_separator(str[i]))
        i++;
    return i;
}

static int count_words(char *str)
{
    int i = 0;
    int nb = 0;

    while (str[i] != '\0') {
        i = skip_separators(str, i);
        if (str[i] != '\0') {
            nb++;
            i = skip_word(str, i);
        }
    }
    return nb;
}

static int word_len(char *str)
{
    int len = 0;

    while (str[len] != '\0' && !is_separator(str[len]))
        len++;
    return len;
}

static char *alloc_word(char *str, int len)
{
    char *word = malloc(sizeof(char) * (len + 1));
    int k = 0;

    if (!word)
        return NULL;
    while (k < len) {
        word[k] = str[k];
        k++;
    }
    word[k] = '\0';
    return word;
}

char **my_str_to_word_array(char *str)
{
    char **array = malloc(sizeof(char *) * (count_words(str) + 1));
    int i = 0;
    int j = 0;
    int len = 0;

    if (!array)
        return NULL;
    while (str[i] != '\0') {
        i = skip_separators(str, i);
        if (str[i] == '\0')
            break;
        len = word_len(&str[i]);
        array[j] = alloc_word(&str[i], len);
        if (!array[j])
            return NULL;
        j++;
        i += len;
    }
    array[j] = NULL;
    return array;
}
