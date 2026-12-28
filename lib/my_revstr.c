/*
** EPITECH PROJECT, 2023
** my_revstr
** File description:
** my_revstr
*/

#include "../include/my.h"
#include <stdio.h>
#include <stdlib.h>

char *my_revstr(char *str)
{
    int len = my_strlen(str);
    int i = 0;
    char *str2 = malloc(sizeof(char) * len + 1);

    len--;
    while (len >= 0) {
        str2[i] = str[len];
        len--;
        i++;
    }
    str2[i] = '\0';
    return str2;
}
