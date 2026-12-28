/*
** EPITECH PROJECT, 2024
** corewar
** File description:
** get_instruction
*/

#include <stdlib.h>
#include <stddef.h>
#include "../include/my.h"
#include <stdio.h>

static char *find_instruction3(char a, char b)
{
    if (a == '0' && b == 'D')
        return my_strdup("lld");
    if (a == '0' && b == 'E')
        return my_strdup("lldi");
    if (a == '0' && b == 'F')
        return my_strdup("lfork");
    if (a == '1' && b == '0')
        return my_strdup("aff");
    else
        return NULL;
}

static char *find_instruction2(char a, char b)
{
    if (a == '0' && b == '7')
        return my_strdup("or");
    if (a == '0' && b == '8')
        return my_strdup("xor");
    if (a == '0' && b == '9')
        return my_strdup("zjmp");
    if (a == '0' && b == 'A')
        return my_strdup("ldi");
    if (a == '0' && b == 'B')
        return my_strdup("sti");
    if (a == '0' && b == 'C')
        return my_strdup("fork");
    return find_instruction3(a, b);
}

static char *find_instruction(all_robot_t *all_robot, int read_index)
{
    char a = all_robot->arena[read_index];
    char b = all_robot->arena[read_index + 1];

    if (a == '0' && b == '1')
        return my_strdup("live");
    if (a == '0' && b == '2')
        return my_strdup("ld");
    if (a == '0' && b == '3')
        return my_strdup("st");
    if (a == '0' && b == '4')
        return my_strdup("add");
    if (a == '0' && b == '5')
        return my_strdup("sub");
    if (a == '0' && b == '6')
        return my_strdup("and");
    return (find_instruction2(a, b));
}

static int fix_instruction(int i, char *instruction)
{
    if (my_strcmp(instruction, "live") == 0)
        i += 8;
    if (my_strcmp(instruction, "zjmp") == 0)
        i += 4;
    if (my_strcmp(instruction, "add") == 0)
        i += 8;
    if (my_strcmp(instruction, "sub") == 0)
        i += 8;
    if (my_strcmp(instruction, "lfork") == 0)
        i += 4;
    if (my_strcmp(instruction, "aff") == 0)
        i += 8;
    return i;
}

static int get_value_coding_bytes2(int decimal, int i)
{
    char *binari = convert_binari(decimal);

    i += 2;
    binari = add_zero_bin(binari);
    for (int i2 = 0; binari[i2] != '\0' && binari[i2 + 1] != '\0'; i2 += 2) {
        if (binari[i2] == '0' && binari[i2 + 1] == '1')
            i += 2;
        if (binari[i2] == '1' && binari[i2 + 1] == '0')
            i += 4;
        if (binari[i2] == '1' && binari[i2 + 1] == '1')
            i += 4;
        if (binari[i2] == '0' && binari[i2 + 1] == '0')
            i += 0;
    }
    return (i);
}

int var_instruction(int i, char *instruction, int decimal)
{
    if (my_strcmp(instruction, "sti") == 0 ||
    my_strcmp(instruction, "ldi") == 0 ||
    my_strcmp(instruction, "fork") == 0 ||
    my_strcmp(instruction, "lldi") == 0) {
        i = get_value_coding_bytes2(decimal, i);
    }
    return i;
}

int get_value_coding_bytes(int decimal, int i)
{
    char *binari = convert_binari(decimal);

    i += 2;
    binari = add_zero_bin(binari);
    for (int i2 = 0; binari[i2] != '\0' && binari[i2 + 1] != '\0'; i2 += 2) {
        if (binari[i2] == '0' && binari[i2 + 1] == '1')
            i += 2;
        if (binari[i2] == '1' && binari[i2 + 1] == '0')
            i += 8;
        if (binari[i2] == '1' && binari[i2 + 1] == '1')
            i += 4;
        if (binari[i2] == '0' && binari[i2 + 1] == '0')
            i += 0;
    }
    return i;
}

int var_instruction2(int i, char *instruction, int decimal)
{
    if (my_strcmp(instruction, "ld") == 0 ||
    my_strcmp(instruction, "st") == 0 ||
    my_strcmp(instruction, "and") == 0 || my_strcmp(instruction, "or") == 0 ||
    my_strcmp(instruction, "xor") == 0 || my_strcmp(instruction, "lld") == 0) {
        i = get_value_coding_bytes(decimal, i);
    }
    return i;
}

int skip_bytes(char *instruction, int i, char *arena)
{
    char *hexa = malloc(sizeof(char) * 3);
    int decimal;

    if (my_strcmp(instruction, "zjmp") == 0) {
        i = zjmp_instruction(instruction, i, arena);
        i -= 2;
        return i;
    }
    hexa[0] = arena[i + 2];
    hexa[1] = arena[i + 3];
    hexa[2] = '\0';
    decimal = hexa_to_decimal(hexa);
    i = fix_instruction(i, instruction);
    i = var_instruction(i, instruction, decimal);
    i = var_instruction2(i, instruction, decimal);
    return i;
}

int get_instruction(all_robot_t *all_robot, int i_robot)
{
    int read_index = all_robot->robot[i_robot]->idx_robot;
    char *instruction = NULL;

    if (all_robot->robot[i_robot]->state == 2)
        return 2;
    if (all_robot->robot[i_robot]->cycle_to_wait > 0) {
        all_robot->robot[i_robot]->cycle_to_wait--;
        return 1;
    }
    instruction = find_instruction(all_robot, read_index);
    if (instruction != NULL) {
        exec_instruction(instruction, all_robot, i_robot, read_index);
        read_index = skip_bytes(instruction, read_index, all_robot->arena);
    }
    read_index += 2;
    all_robot->robot[i_robot]->idx_robot = read_index;
}
