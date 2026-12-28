/*
** EPITECH PROJECT, 2024
** init_robot_cmd.c
** File description:
** init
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

static int size_of_file(char const *file_path)
{
    struct stat s;

    stat(file_path, &s);
    return (s.st_size);
}

char *int_to_str(int nb1)
{
    int len = nb_len(nb1);
    char *nb = malloc(sizeof(char) * (len + 1));
    int div = 1;
    int i = 0;

    for (int len2 = len; len2 > 1; len2--) {
        div *= 10;
    }
    while (div >= 1) {
        nb[i] = ((nb1 / div) + 48);
        nb1 -= div * (nb1 / div);
        div /= 10;
        i++;
    }
    nb[i] = '\0';
    return nb;
}

static char *nbt_to_char_hexa(int nbr, char *resultat, int i)
{
    char hex_digits[16] = "0123456789ABCDEF";
    int quot = 0;
    int r = 0;

    while (nbr != 0) {
        quot = nbr / 16;
        r = nbr % 16;
        nbr = nbr / 16;
        resultat[i] = hex_digits[r];
        i++;
    }
    resultat[i] = '\0';
    return resultat;
}

char *decimal(int nbr)
{
    char *resultat;
    int i = nbr;
    int a = 0;

    for (; i != 0; i /= 16)
        a++;
    resultat = malloc(sizeof(char) * (a + 1));
    i = 0;
    if (nbr == 0) {
        resultat = malloc(sizeof(char) * (2));
        resultat[0] = '0';
        i++;
    }
    return nbt_to_char_hexa(nbr, resultat, i);
}

char **decimal_to_hexadecimal(robot_t *robot)
{
    int i = 0;
    char *tmp;
    char *tmp1;

    robot->hexa = malloc(sizeof(char *) * (robot->size_file) + sizeof(NULL));
    for (; i < robot->size_file; i++) {
        tmp = decimal(robot->decimal[i]);
        tmp1 = inverse_str(tmp);
        if (my_strlen(tmp1) == 1)
            tmp1 = my_strcpy("0\0", tmp1);
        robot->hexa[i] = my_strdup(tmp1);
    }
    robot->hexa[i] = NULL;
    return robot->hexa;
}

void save_robot_instruction(robot_t *robot)
{
    int fd = 0;
    int nb = 0;
    int size_file = size_of_file(robot->name);
    int n = 0;

    robot->size_file = size_file - NAME_COM - 16;
    robot->decimal = malloc(sizeof(int) * (size_file - NAME_COM));
    robot->deci_char = malloc(sizeof(char *) * (size_file - NAME_COM + 1));
    fd = open(robot->name, O_RDONLY);
    for (int i = 0; i < size_file; i++) {
        read(fd, &nb, 1);
        if (i <= NAME_COM + 15)
            continue;
        robot->decimal[n] = nb;
        robot->deci_char[n] = int_to_str(nb);
        n++;
    }
    robot->deci_char[n] = NULL;
    robot->hexa = decimal_to_hexadecimal(robot);
    close(fd);
}

void save_all_robot_instruction(all_robot_t *all_robot)
{
    for (int i = 0; i < all_robot->nb_robot; i++)
        save_robot_instruction(all_robot->robot[i]);
}
