/*
** EPITECH PROJECT, 2024
** corewar
** File description:
** error handling
*/

#include "../include/my.h"
#include <stdlib.h>

static int my_strnum(char *str)
{
    for (int i = 0; str[i] != '\0'; i++) {
        if (!(str[i] >= 48 && str[i] <= 57))
            return 1;
    }
    return 0;
}

static int verif_args(char **av, int i)
{
    if (my_strcmp(av[i], "-dump") == 0) {
        if (av[i + 1] == NULL || my_strnum(av[i + 1]) != 0)
            return 84;
    }
    if (my_strcmp(av[i], "-a") == 0) {
        if (av[i + 1] == NULL || my_strnum(av[i + 1]) != 0)
            return 84;
    }
    if (my_strcmp(av[i], "-n") == 0) {
        if (av[i + 1] == NULL || my_strnum(av[i + 1]) != 0)
            return 84;
    }
    return 0;
}

int error_handling_parsing(int nb_robot, char **av, int ac)
{
    for (int i = 1; av[i] != NULL; i++) {
        if (verif_args(av, i) == 84)
            return 84;
    }
    return 0;
}
