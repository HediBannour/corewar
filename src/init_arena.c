/*
** EPITECH PROJECT, 2024
** init_arena.c
** File description:
** init_arena.c
*/

#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include "../include/op.h"
#include "../include/my.h"
#include "../include/robot.h"
#include "../include/corewar.h"
#include <stdio.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int count_char_in_array(char **array)
{
    int size = 0;

    for (int i = 0; array[i] != NULL; i++) {
        for (int j = 0; array[i][j] != '\0'; j++) {
            size++;
        }
    }
    return size;
}

char *array_to_str(char **array)
{
    int size_res = count_char_in_array(array);
    char *res = malloc(sizeof(char) * (size_res + 1));
    int index = 0;

    for (int i = 0; array[i] != NULL; i++) {
        for (int j = 0; array[i][j] != '\0'; j++) {
            res[index] = array[i][j];
            index++;
        }
    }
    res[index] = '\0';
    return res;
}

int size_free_in_arena_if_no_load_adresse(all_robot_t *r)
{
    int size = MEM_SIZE;

    for (int i = 0; i < r->nb_robot; i++) {
        size -= r->robot[i]->size_file;
    }
    return size;
}

char *put_robot_in_arena(robot_t *r, int index, int nbr_robot, char *arena)
{
    int size = MEM_SIZE / nbr_robot;
    static int index_zero = 0;
    char *hexa_in_str = array_to_str(r->hexa);
    int ind = 0;

    for (int i = index; hexa_in_str[i - index] != '\0'; i++)
        arena[in_memory(i)] = hexa_in_str[i - index];
    free(hexa_in_str);
    return arena;
}

static char *init_arena(char *arena)
{
    int i = 0;

    arena = malloc(sizeof(char) * (MEM_SIZE + 1));
    for (; i < MEM_SIZE; i++)
        arena[i] = '0';
    arena[i] = '\0';
    return arena;
}

void create_arena(all_robot_t *r)
{
    char *arena = init_arena(arena);
    int index = 0;
    int size_interval = MEM_SIZE / r->nb_robot;
    int in = 0;

    for (int i = 0; i < r->nb_robot; i++) {
        if (r->robot[i]->a != NULL) {
            in = my_getnbr(r->robot[i]->a);
            arena = put_robot_in_arena(r->robot[i], in, r->nb_robot, arena);
            r->robot[i]->idx_robot = in;
            index += size_interval;
            continue;
        }
        r->robot[i]->idx_robot = index;
        arena = put_robot_in_arena(r->robot[i], index, r->nb_robot, arena);
        index += size_interval;
    }
    r->arena = my_strdup(arena);
}
