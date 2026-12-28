/*
** EPITECH PROJECT, 2023
** robot_h
** File description:
** robot_h
*/

#ifndef ROBOT_H_
    #define ROBOT_H_

typedef struct robot_s {
    char *live_value;
    int n;
    char *a;
    char *name;
    char *name_printable;
    int *decimal;
    char **deci_char;
    char **hexa;
    int size_file;
    int idx_robot;
    int idx_actual;
    int cycle_to_wait;
    int *r;
    int state;
} robot_t;

typedef struct all_robot_s {
    robot_t **robot;
    int dump;
    int nb_robot;
    int cycle_to_die;
    int nb_live;
    int total_cycle;
    int nbr_robot_alive;
    char *arena;
    int i_robot_last_live;
} all_robot_t;

void create_arena(all_robot_t *r);
#endif /* ROBOT_H_ */
