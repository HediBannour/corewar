/*
** EPITECH PROJECT, 2024
** corewar.c
** File description:
** corewar.c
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

static void free_tab(char **tab)
{
    for (int i = 0; tab[i] != NULL; i++)
        free(tab[i]);
    free(tab);
}

void free_all(all_robot_t *all_robot)
{
    for (int i = 0; i < all_robot->nb_robot; i++) {
        free_tab(all_robot->robot[i]->deci_char);
        free_tab(all_robot->robot[i]->hexa);
        free(all_robot->robot[i]->r);
        free(all_robot->robot[i]->name);
        free(all_robot->robot[i]->name_printable);
        free(all_robot->robot[i]->decimal);
        free(all_robot->robot[i]->a);
        free(all_robot->robot[i]);
    }
    free(all_robot->arena);
}

void my_show_array(char **array)
{
    for (int i = 0; array[i] != NULL; i++) {
        my_printf("%s\n", array[i]);
    }
}

void my_show_struct(robot_t *r)
{
    my_show_array(r->deci_char);
    my_printf("\n========================================\n");
    my_show_array(r->hexa);
    my_printf("\n========================================\n");
    my_printf("size int tab = %d\n", r->size_file);
    my_printf("\n========================================\n");
    for (int i = 0; i < r->size_file; i++)
        my_printf("%d\n", r->decimal[i]);
    my_printf("\n========================================\n");
    my_printf("%s\n", r->name);
}

void init_register(all_robot_t *all_robot)
{
    for (int i = 0; i < all_robot->nb_robot; i++) {
        all_robot->robot[i]->state = 0;
        all_robot->robot[i]->cycle_to_wait = 0;
        all_robot->robot[i]->r = malloc(sizeof(int) * 17);
        for (int i2 = 0; i2 <= 16; i2++)
            all_robot->robot[i]->r[i2] = 0;
    }
}

int main(int ac, char **av)
{
    all_robot_t all_robot;
    corewar_t *cor = malloc(sizeof(corewar_t));

    if (get_robot(ac, av, &all_robot) == 84)
        return 84;
    save_all_robot_instruction(&all_robot);
    create_arena(&all_robot);
    init_register(&all_robot);
    boucle(&all_robot);
    free_all(&all_robot);
    return 0;
}
