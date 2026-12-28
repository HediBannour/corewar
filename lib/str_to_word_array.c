/*
** EPITECH PROJECT, 2024
** minishell
** File description:
** minishell
*/

#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "./my_printf/include/my.h"

int check_if_slach(char *str)
{
    int a = 1;

    for (int i = 0; str[i] != '\0'; i++)
        if (str[i] == '/')
            a = 0;
    return a;
}

static char *clean_str_bis(int count, char *result)
{
    int j = 0;
    char *clean = malloc(sizeof(char) * (count));

    for (j = 0; result[j] != '\0'; j++)
        clean[j] = result[j];
    clean[j] = '\0';
    return clean;
}

char *valide_string(char *s)
{
    int count = 0;
    char *result = malloc(sizeof(char) * my_strlen(s));

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i + 1] != '\0' && (s[i] == '\n' || s[i] == '\t' || s[i] == ' '))
            i++;
        if (s[i] != '\n' && s[i] != '\t' && s[i] != ' ') {
            result[count] = s[i];
            count++;
        }
        if ((s[i] != '\0' && s[i] != ' ' && s[i] != '\t' && s[i] != '\n') &&
        (s[i + 1] != '\0' && (s[i + 1] == '\n' || s[i + 1] == ' ' ||
        s[i + 1] == '\t'))) {
            result[count] = ' ';
            count++;
        }
    }
    result[count - 1] = '\0';
    return clean_str_bis(count, result);
}

int count_word(char *str, char separateur)
{
    int nbr_of_word = 0;
    int new_world = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == separateur && str[i + 1] != separateur)
            new_world = 1;
        if (str[i] != separateur && new_world == 1) {
            nbr_of_word++;
            new_world = 0;
        }
    }
    return nbr_of_word + 1;
}

static count_word_t *count_byte_bis(char *str, char s, count_word_t *st, int i)
{
        if (str[i] != s) {
            st->count++;
        }
        if (str[i] == s) {
            if (st->count > 0) {
                st->size_array_of_str[st->k] = st->count;
                st->k++;
                st->count = 0;
            }
        }
    return st;
}

static int *count_nbr_of_byte(char *str, char separateur)
{
    int nbr_of_word = count_word(str, separateur);
    count_word_t *st = malloc(sizeof(count_word_t));

    st->size_array_of_str = malloc(sizeof(int) * (nbr_of_word + 1));
    st->count = 0;
    st->k = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        st = count_byte_bis(str, separateur, st, i);
        if (i == my_strlen(str))
            return st->size_array_of_str;
    }
    if (st->count > 0) {
        st->size_array_of_str[st->k] = st->count;
        st->count = 0;
    }
    st->size_array_of_str[nbr_of_word] = 0;
    return st->size_array_of_str;
}

word_array_t *str_word_array_bis(char *str, char sep, int i, word_array_t *st)
{
    for (int j = 0; j < st->b; j++) {
        while (str[st->a] == sep) {
            st->a++;
        }
        if (str[st->a] != sep) {
            st->array[i][j] = str[st->a];
            st->a++;
        }
    }
    st->array[i][st->b] = '\0';
    return st;
}

char **str_word_array(char *str, char separateur)
{
    int nbr_word = count_word(str, separateur);
    int *tmp = count_nbr_of_byte(str, separateur);
    word_array_t *stru = malloc(sizeof(word_array_t));

    stru->a = 0;
    stru->array = malloc(sizeof(char *) * (nbr_word + 1));
    for (int i = 0; i < nbr_word; i++) {
        stru->b = tmp[i];
        stru->array[i] = malloc(sizeof(char) * (stru->b + 1));
        stru = str_word_array_bis(str, separateur, i, stru);
    }
    stru->array[nbr_word] = NULL;
    return stru->array;
}
