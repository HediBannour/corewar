/*
** EPITECH PROJECT, 2024
** robot facto
** File description:
** conv
*/

#include "../include/my.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int verif_bin(char *bin)
{
    for (int i = 0; bin[i] != '\0'; i++)
        if (bin[i] == '1')
            return 1;
    return 0;
}

int conv_bin_decimal(char *bin)
{
    int len = my_strlen(bin);
    int nb = 0;
    int i = 0;
    int index = 1;

    for (int index = 1; verif_bin(bin) != 0; index = 1) {
        len = my_strlen(bin);
        i = 0;
        for (; bin[i] != '1'; i++);
        len -= i;
        len -= 1;
        bin[i] = '0';
        for (int i = 0; i < len; i++)
            index *= 2;
        nb += index;
    }
    return nb;
}

static char *verif_perfect(char *str, int nb, int i)
{
    int index = 0;

    str[index] = '1';
    index++;
    for (; i > 1; i /= 2) {
        str[index] = '0';
        index++;
    }
    str[index] = '\0';
    return str;
}

static int len_binari(int nb)
{
    int len = 0;
    int i = 1;

    for (; i < nb; i *= 2)
        len++;
    return len;
}

char *convert_binari(int nb)
{
    char *str = malloc(sizeof(char) * (len_binari(nb) + 1) + 2);
    int i = 1;
    int index = 0;

    for (; i < nb; i *= 2);
    if (i == nb)
        return (verif_perfect(str, nb, i));
    i /= 2;
    for (; i >= 1; i /= 2) {
        if (i > nb) {
            str[index] = '0';
            index++;
        } else {
            str[index] = '1';
            index++;
            nb -= i;
        }
    }
    str[index] = '\0';
    return str;
}

static int adding_count(char *nb_str, int i2, int i, int count)
{
    if (nb_str[i] == '1')
        count += i2;
    return count;
}

char *convert_hexa(char *nb_str)
{
    char *hexa = malloc(sizeof(char) * my_strlen(nb_str) + 2);
    int i3 = 0;
    int i = my_strlen(nb_str);
    int count = 0;

    i--;
    while (i >= 0) {
        for (int i2 = 1; i2 <= 8 && i >= 0; i2 *= 2) {
            count = adding_count(nb_str, i2, i, count);
            i--;
        }
        if (count >= 10)
            hexa[i3] = count + 87;
        else
            hexa[i3] = count + 48;
        i3++;
        count = 0;
    }
    hexa[i3] = '\0';
    return my_revstr(hexa);
}
