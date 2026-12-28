/*
** EPITECH PROJECT, 2023
** my_strcat
** File description:
** my_strcat
*/

#include "../include/my.h"

char *my_strcat(char *dest, char const *src)
{
    int i = my_strlen(dest);
    int i2 = 0;

    while (src[i2] != '\0') {
        dest[i] = src[i2];
        i2++;
        i++;
    }
    dest[i] = '\0';
    return dest;
}
