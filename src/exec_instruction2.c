/*
** EPITECH PROJECT, 2024
** exec2.c
** File description:
** exec2.c
*/

#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>
#include "../include/my.h"
#include "../include/robot.h"
#include "../include/op.h"

/* the memory is circular: after its last address comes the first one */
int in_memory(int i)
{
    i %= MEM_SIZE;
    return i < 0 ? i + MEM_SIZE : i;
}

int is_register(int i)
{
    return i >= 1 && i <= REG_NUMBER;
}

int arena_hexa_to_decimal(int i1, int i2, char *arena)
{
    char hexa[3] = {arena[in_memory(i1)], arena[in_memory(i2)], '\0'};

    return hexa_to_decimal(hexa);
}

static void ldi_instruction(all_robot_t *all_robot, int i, int read_index)
{
    all_robot->robot[i]->cycle_to_wait = 25;
}

static void sti_instruction(all_robot_t *all_robot, int i, int read_index)
{
    all_robot->robot[i]->cycle_to_wait = 25;
}

static void fork_instruction(all_robot_t *all_robot, int i, int read_index)
{
    all_robot->robot[i]->cycle_to_wait = 800;
}

void lld_instruction(all_robot_t *all_robot, int i, int read_index)
{
    all_robot->robot[i]->cycle_to_wait = 10;
}

void lldi_instruction(all_robot_t *all_robot, int i, int read_index)
{
    all_robot->robot[i]->cycle_to_wait = 50;
}

void lfork_instruction(all_robot_t *all_robot, int i, int read_index)
{
    all_robot->robot[i]->cycle_to_wait = 1000;
}

static void aff_instruction(all_robot_t *all_robot, int i_robot, int i)
{
    int deci = arena_hexa_to_decimal(i + 2, i + 3, all_robot->arena);
    char *bin = convert_binari(deci);
    int i_reg_res = arena_hexa_to_decimal(i + 4, i + 5, all_robot->arena);

    bin = add_zero_bin(bin);
    if ((bin[0] != '0' && bin[1] != '1') || !is_register(i_reg_res))
        return;
    my_printf("%d\n", all_robot->robot[i_robot]->r[i_reg_res]);
    all_robot->robot[i_robot]->cycle_to_wait = 2;
}

void exec_instruction2(char *cmd, all_robot_t *all_robot, int i, int read_i)
{
    if (my_strcmp(cmd, "ldi") == 0)
        ldi_instruction(all_robot, i, read_i);
    if (my_strcmp(cmd, "sti") == 0)
        sti_instruction(all_robot, i, read_i);
    if (my_strcmp(cmd, "fork") == 0)
        fork_instruction(all_robot, i, read_i);
    if (my_strcmp(cmd, "lld") == 0)
        lld_instruction(all_robot, i, read_i);
    if (my_strcmp(cmd, "lldi") == 0)
        lldi_instruction(all_robot, i, read_i);
    if (my_strcmp(cmd, "lfork") == 0)
        lfork_instruction(all_robot, i, read_i);
    if (my_strcmp(cmd, "aff") == 0)
        aff_instruction(all_robot, i, read_i);
}
