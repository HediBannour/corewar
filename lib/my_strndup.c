/*
** EPITECH PROJECT, 2024
** my_strndup.c
** File description:
** my_strndup
*/

#include <stdlib.h>
#include "my.h"

char *my_strndup(char *src, int a)
{
    char *dest = malloc(sizeof(char) * (a + 2));
    int i = 0;

    while (i <= a) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return dest;
}
