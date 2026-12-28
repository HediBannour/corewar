/*
** EPITECH PROJECT, 2024
** cycle_gestion.c
** File description:
** cycle_gestion.c
*/

#include <unistd.h>
#include <stdio.h>
#include "../include/op.h"
#include "../include/my.h"
#include "../include/corewar.h"
#include <stdio.h>
#include <stdlib.h>

void state_robot(all_robot_t *all_robot)
{
    for (int i = 0; i < all_robot->nb_robot; i++) {
        if (all_robot->robot[i]->state == 0) {
            all_robot->robot[i]->state = 2;
            all_robot->nbr_robot_alive--;
        }
        if (all_robot->robot[i]->state == 1)
            all_robot->robot[i]->state = 0;
    }
}

void boucle_dump(all_robot_t *all_robot, int nb_boucle)
{
    int nb_boucle_total = 1;

    all_robot->nb_live = 0;
    for (int i = 1; 1; i++) {
        for (int i_robot = 0; i_robot < all_robot->nb_robot; i_robot++)
            get_instruction(all_robot, i_robot);
        if (nb_boucle_total >= nb_boucle)
            return;
        if (i >= all_robot->cycle_to_die) {
            i = 0;
            state_robot(all_robot);
        }
        nb_boucle_total++;
    }
}

void boucle_no_dump(all_robot_t *all_robot)
{
    int i = 1;

    all_robot->nb_live = 0;
    for (int i = 1; 1; i++) {
        for (int i_robot = 0; i_robot < all_robot->nb_robot; i_robot++)
            get_instruction(all_robot, i_robot);
        if (all_robot->nbr_robot_alive <= 1)
            return;
        if (i >= all_robot->cycle_to_die) {
            i = 0;
            state_robot(all_robot);
        }
    }
}

void boucle(all_robot_t *all_robot)
{
    int nb_boucle = all_robot->dump;
    int i_last;

    all_robot->nbr_robot_alive = all_robot->nb_robot;
    all_robot->cycle_to_die = 1536;
    all_robot->i_robot_last_live = 0;
    if (nb_boucle == 0) {
        boucle_no_dump(all_robot);
        i_last = all_robot->i_robot_last_live;
        my_printf("The player %d", all_robot->robot[i_last]->n);
        my_printf("(%s) has won.\n", all_robot->robot[i_last]->name_printable);
        return;
    }
    boucle_dump(all_robot, nb_boucle);
    i_last = all_robot->i_robot_last_live;
    my_printf("The player %d", all_robot->robot[i_last]->n);
    my_printf("(%s) has won.\n", all_robot->robot[i_last]->name_printable);
}
