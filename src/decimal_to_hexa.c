/*
** EPITECH PROJECT, 2024
** bscorewar
** File description:
** get champion infos
*/

#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include "../include/op.h"
#include "../include/my.h"
#include "../include/corewar.h"
#include <stdio.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

char *inverse_str(char *str)
{
    int size_str = my_strlen(str);
    char *res = malloc(sizeof(char) * (size_str + 1));

    for (int i = 0; i < size_str; i++)
        res[i] = str[size_str - 1 - i];
    res[size_str] = '\0';
    return res;
}

int nb_len(int nb)
{
    int div = 10;
    int i = 1;

    while ((nb / div) >= 1) {
        div *= 10;
        i++;
    }
    return i;
}
