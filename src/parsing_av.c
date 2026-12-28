/*
** EPITECH PROJECT, 2024
** corewar
** File description:
** parsing_av
*/

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include "../include/my.h"
#include "../include/robot.h"
#include "../include/op.h"

static char *rm_cor_from_name(char *str)
{
    char **array = str_word_array(str, '/');
    int file_position = 0;
    int size_str = 0;
    char *tmp = NULL;
    char *final = NULL;
    int i = 0;

    for (file_position = 0; array[file_position] != NULL; file_position++);
    file_position -= 1;
    tmp = my_strdup(array[file_position]);
    for (size_str = 0; tmp[size_str]; size_str++);
    size_str = size_str - 4;
    final = malloc(sizeof(char) * (size_str + 1));
    for (i = 0; i < (size_str); i++) {
        final[i] = tmp[i];
    }
    final[i] = '\0';
    return final;
}

int get_nb_robot(int ac, char **av)
{
    int len;
    int nb_robot = 0;

    for (int i = 0; av[i] != NULL; i++) {
        len = my_strlen(av[i]);
        if (len >= 4 && av[i][len - 1] == 'r' && av[i][len - 2] == 'o' &&
        av[i][len - 3] == 'c' && av[i][len - 4] == '.')
            nb_robot++;
    }
    return nb_robot;
}

int parsing_args(char **av, robot_t *robot, int i_av, int n)
{
    int i = i_av;

    robot->a = NULL;
    robot->n = n;
    for (; av[i] != NULL && (my_strcmp(av[i], "-n") == 0 ||
    my_strcmp(av[i], "-a") == 0); i++) {
        if (my_strcmp(av[i], "-n") == 0 && av[i + 1] != NULL) {
            robot->n = my_getnbr(av[i + 1]);
            i++;
        }
        if (my_strcmp(av[i], "-a") == 0 && av[i + 1] != NULL) {
            robot->a = my_strdup(av[i + 1]);
            i++;
        }
    }
    robot->name_printable = rm_cor_from_name(av[i]);
    robot->name = my_strdup(av[i]);
    return i + 1;
}

int error_handling_robot(all_robot_t *all_robot, int nb_robot)
{
    int fd = 0;

    for (int i = 0; i < nb_robot; i++) {
        fd = open(all_robot->robot[i]->name, S_IWUSR);
        if (fd < 0) {
            close(fd);
            return 84;
        }
        close(fd);
    }
    return 0;
}

static int get_i_av(char **av, all_robot_t *all_robot)
{
    int i_av = 1;

    if (my_strcmp(av[1], "-dump") == 0 && av[2] != NULL) {
        all_robot->dump = my_getnbr(av[2]);
        i_av = 3;
    } else
        all_robot->dump = 0;
    return i_av;
}

int get_robot(int ac, char **av, all_robot_t *all_robot)
{
    int nb_robot = get_nb_robot(ac, av);
    int i_av = 1;
    int n = 1;

    if (nb_robot < 2)
        return 84;
    if (error_handling_parsing(nb_robot, av, ac) == 84)
        return 84;
    i_av = get_i_av(av, all_robot);
    all_robot->robot = malloc(sizeof(robot_t) * nb_robot);
    for (int i = 0; i < nb_robot; i++) {
        all_robot->robot[i] = malloc(sizeof(robot_t));
        i_av = parsing_args(av, all_robot->robot[i], i_av, n);
        n++;
    }
    all_robot->nb_robot = nb_robot;
    return (error_handling_robot(all_robot, nb_robot));
}
