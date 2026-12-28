/*
** EPITECH PROJECT, 2024
** corewar
** File description:
** exec instruction
*/

#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>
#include "../include/my.h"
#include "../include/robot.h"
#include "../include/op.h"

static void live_instruction(all_robot_t *all_robot, int i)
{
    all_robot->nb_live++;
    my_printf("The player %d", all_robot->robot[i]->n);
    my_printf("(%s) is alive.\n", all_robot->robot[i]->name_printable);
    all_robot->i_robot_last_live = i;
    all_robot->robot[i]->state = 1;
    if (all_robot->nb_live >= 40) {
        all_robot->nb_live = 0;
        if (all_robot->nbr_robot_alive > 1) {
            all_robot->cycle_to_die -= CYCLE_DELTA;
        }
    }
    all_robot->robot[i]->cycle_to_wait = 10;
}

static void ld_instruction(all_robot_t *all_robot, int i_robot, int i)
{
    int deci = arena_hexa_to_decimal(i + 2, i + 3, all_robot->arena);
    char *bin = convert_binari(deci);
    int res;
    int i_reg_res;
    int i_reg;

    bin = add_zero_bin(bin);
    if (bin[0] != '0' && bin[1] != '1')
        return;
    i_reg_res = arena_hexa_to_decimal(i + 6, i + 7, all_robot->arena);
    if (bin[0] == '0' && bin[1] == '1') {
        i_reg = arena_hexa_to_decimal(i + 4, i + 5, all_robot->arena);
        if (!is_register(i_reg) || !is_register(i_reg_res))
            return;
        all_robot->robot[i_robot]->r[i_reg_res] =
            all_robot->robot[i_robot]->r[i_reg];
    }
    all_robot->robot[i_robot]->cycle_to_wait = 5;
}

void st_instruction(all_robot_t *all_robot, int i, int read_index)
{
    all_robot->robot[i]->cycle_to_wait = 5;
}

static void add_instruction(all_robot_t *all_robot, int i_robot, int i)
{
    int i1 = arena_hexa_to_decimal(i + 4, i + 5, all_robot->arena);
    int i2 = arena_hexa_to_decimal(i + 6, i + 7, all_robot->arena);
    int i3 = arena_hexa_to_decimal(i + 8, i + 9, all_robot->arena);
    int res = 0;

    if (!is_register(i1) || !is_register(i2) || !is_register(i3))
        return;
    res = all_robot->robot[i_robot]->r[i1] + all_robot->robot[i_robot]->r[i2];
    all_robot->robot[i_robot]->r[i3] = res;
    all_robot->robot[i_robot]->cycle_to_wait = 10;
}

static void sub_instruction(all_robot_t *all_robot, int i_robot, int i)
{
    int i1 = arena_hexa_to_decimal(i + 4, i + 5, all_robot->arena);
    int i2 = arena_hexa_to_decimal(i + 6, i + 7, all_robot->arena);
    int i3 = arena_hexa_to_decimal(i + 8, i + 9, all_robot->arena);
    int res = 0;

    if (!is_register(i1) || !is_register(i2) || !is_register(i3))
        return;
    res = all_robot->robot[i_robot]->r[i1] - all_robot->robot[i_robot]->r[i2];
    all_robot->robot[i_robot]->r[i3] = res;
    all_robot->robot[i_robot]->cycle_to_wait = 10;
}

static void and_instruction(all_robot_t *all_robot, int i_robot, int i)
{
    int deci = arena_hexa_to_decimal(i + 2, i + 3, all_robot->arena);
    char *bin = convert_binari(deci);
    int deci1 = arena_hexa_to_decimal(i + 4, i + 5, all_robot->arena);
    char *bin1 = convert_binari(deci1);
    int i_reg_res = arena_hexa_to_decimal(i + 6, i + 7, all_robot->arena);

    if (!is_register(i_reg_res))
        return;
    if ((bin[0] != '0' && bin[1] != '1') && (bin1[0] != '0' && bin1[1] != '1'))
        all_robot->robot[i_robot]->r[i_reg_res] = 1;
    else
        all_robot->robot[i_robot]->r[i_reg_res] = 0;
    all_robot->robot[i_robot]->cycle_to_wait = 6;
}

void or_instruction(all_robot_t *all_robot, int i_robot, int i)
{
    int deci = arena_hexa_to_decimal(i + 2, i + 3, all_robot->arena);
    char *bin = convert_binari(deci);
    int deci1 = arena_hexa_to_decimal(i + 4, i + 5, all_robot->arena);
    char *bin1 = convert_binari(deci1);
    int i_reg_res = arena_hexa_to_decimal(i + 6, i + 7, all_robot->arena);

    if (!is_register(i_reg_res))
        return;
    if ((bin[0] != '0' && bin[1] != '1') || (bin1[0] != '0' && bin1[1] != '1'))
        all_robot->robot[i_robot]->r[i_reg_res] = 1;
    else
        all_robot->robot[i_robot]->r[i_reg_res] = 0;
    all_robot->robot[i_robot]->cycle_to_wait = 6;
}

void xor_instruction(all_robot_t *all_robot, int i_robot, int i)
{
    int deci = arena_hexa_to_decimal(i + 2, i + 3, all_robot->arena);
    char *bin = convert_binari(deci);
    int deci1 = arena_hexa_to_decimal(i + 4, i + 5, all_robot->arena);
    char *bin1 = convert_binari(deci1);
    int i_reg_res = arena_hexa_to_decimal(i + 6, i + 7, all_robot->arena);

    if (!is_register(i_reg_res))
        return;
    if ((bin[0] != '0' && bin[1] != '0') || (bin1[0] != '1' && bin1[1] != '1'))
        all_robot->robot[i_robot]->r[i_reg_res] = 0;
    if ((bin[0] != '0' && bin[1] != '1') || (bin1[0] != '1' && bin1[1] != '0'))
        all_robot->robot[i_robot]->r[i_reg_res] = 1;
    all_robot->robot[i_robot]->cycle_to_wait = 6;
}

int zjmp_instruction(char *instruction, int i, char *arena)
{
    int high = arena_hexa_to_decimal(i + 2, i + 3, arena);
    int low = arena_hexa_to_decimal(i + 4, i + 5, arena);
    int offset = high * 256 + low;

    if (offset > 32767)
        offset -= 65536;
    return i + (offset % IDX_MOD) * 2;
}

void exec_instruction(char *cmd, all_robot_t *all_robot, int i, int read_index)
{
    if (my_strcmp(cmd, "live") == 0)
        live_instruction(all_robot, i);
    if (my_strcmp(cmd, "ld") == 0)
        ld_instruction(all_robot, i, read_index);
    if (my_strcmp(cmd, "st") == 0)
        st_instruction(all_robot, i, read_index);
    if (my_strcmp(cmd, "add") == 0)
        add_instruction(all_robot, i, read_index);
    if (my_strcmp(cmd, "sub") == 0)
        sub_instruction(all_robot, i, read_index);
    if (my_strcmp(cmd, "and") == 0)
        and_instruction(all_robot, i, read_index);
    if (my_strcmp(cmd, "or") == 0)
        or_instruction(all_robot, i, read_index);
    if (my_strcmp(cmd, "xor") == 0)
        xor_instruction(all_robot, i, read_index);
    exec_instruction2(cmd, all_robot, i, read_index);
}
