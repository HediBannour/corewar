/*
** EPITECH PROJECT, 2024
** corewar
** File description:
** hexa to decimal
*/

#include "../include/my.h"
#include <stdlib.h>

int compute_power(int nb, int p)
{
    if (p < 0)
        return (0);
    if (p == 0)
        return (1);
    if (p > 1) {
        nb = nb * compute_power(nb, p - 1);
    }
    return (nb);
}

char *add_zero_bin(char *binari)
{
    int len = my_strlen(binari);
    int len_save = len;
    char *binari_save = my_strdup(binari);

    if (((len / 2) * 2) == len_save)
        return binari;
    binari = malloc(sizeof(char) * len + 2);
    binari[0] = '0';
    binari[1] = '\0';
    my_strcat(binari, binari_save);
    return binari;
}

static int find_the_index(char h)
{
    char hex_digits[16] = "0123456789ABCDEF";

    for (int i = 0; hex_digits[i] != '\0'; i++) {
        if (h == hex_digits[i])
            return i;
    }
    return 84;
}

int hexa_to_decimal_4(char *hexa)
{
    int res = 0;
    int index1 = find_the_index(hexa[0]);
    int index2 = find_the_index(hexa[1]);
    int index3 = find_the_index(hexa[2]);
    int index4 = find_the_index(hexa[3]);

    res = (index1 * compute_power(16, 3)) + (index2 * compute_power(16, 2));
    res += (index3 * 16) + index4;
    return res;
}

int hexa_to_decimal(char *hexa)
{
    int res = 0;
    int index1 = find_the_index(hexa[0]);
    int index2 = find_the_index(hexa[1]);

    res = (index1 * 16) + index2;
    return res;
}
