/*
** EPITECH PROJECT, 2024
** save_live.c
** File description:
** save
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

static char *find_instruction_str2(char *a)
{
    if (my_strcmp("09", a) == 0)
        return my_strdup("zjmp");
    if (my_strcmp("0A", a) == 0)
        return my_strdup("ldi");
    if (my_strcmp("0B", a) == 0)
        return my_strdup("sti");
    if (my_strcmp("0C", a) == 0)
        return my_strdup("fork");
    if (my_strcmp("0D", a) == 0)
        return my_strdup("lld");
    if (my_strcmp("0E", a) == 0)
        return my_strdup("lldi");
    if (my_strcmp("0F", a) == 0)
        return my_strdup("lfork");
    if (my_strcmp("10", a) == 0)
        return my_strdup("aff");
    else
        return NULL;
}

static char *find_instruction_str(char *a)
{
    if (my_strcmp("01", a) == 0)
        return my_strdup("live");
    if (my_strcmp("02", a) == 0)
        return my_strdup("ld");
    if (my_strcmp("03", a) == 0)
        return my_strdup("st");
    if (my_strcmp("04", a) == 0)
        return my_strdup("add");
    if (my_strcmp("05", a) == 0)
        return my_strdup("sub");
    if (my_strcmp("06", a) == 0)
        return my_strdup("and");
    if (my_strcmp("07", a) == 0)
        return my_strdup("or");
    if (my_strcmp("08", a) == 0)
        return my_strdup("xor");
    return (find_instruction_str2(a));
}

static int fixed_instruction(int i, char *instruction)
{
    if (my_strcmp(instruction, "live") == 0)
        i += 4;
    if (my_strcmp(instruction, "zjump") == 0)
        i += 2;
    if (my_strcmp(instruction, "add") == 0)
        i += 4;
    if (my_strcmp(instruction, "sub") == 0)
        i += 4;
    if (my_strcmp(instruction, "lfork") == 0)
        i += 2;
    if (my_strcmp(instruction, "aff") == 0)
        i += 4;
    return i;
}

static int get_coding_bytes_of_value2(int decimal, int i)
{
    char *binari = convert_binari(decimal);

    i++;
    binari = add_zero_bin(binari);
    for (int i2 = 0; binari[i2] != '\0' && binari[i2 + 1] != '\0'; i2 += 2) {
        if (binari[i2] == '0' && binari[i2 + 1] == '1')
            i += 1;
        if (binari[i2] == '1' && binari[i2 + 1] == '0')
            i += 2;
        if (binari[i2] == '1' && binari[i2 + 1] == '1')
            i += 2;
        if (binari[i2] == '0' && binari[i2 + 1] == '0')
            i += 0;
    }
    return (i);
}

static int get_coding_bytes_of_value(int decimal, int i)
{
    char *binari = convert_binari(decimal);

    i++;
    binari = add_zero_bin(binari);
    for (int i2 = 0; binari[i2] != '\0' && binari[i2 + 1] != '\0'; i2 += 2) {
        if (binari[i2] == '0' && binari[i2 + 1] == '1')
            i += 1;
        if (binari[i2] == '1' && binari[i2 + 1] == '0')
            i += 4;
        if (binari[i2] == '1' && binari[i2 + 1] == '1')
            i += 2;
        if (binari[i2] == '0' && binari[i2 + 1] == '0')
            i += 0;
    }
    return i;
}

int varia_instruction2(int i, char *instruction, int decimal)
{
    if (my_strcmp(instruction, "ld") == 0 ||
    my_strcmp(instruction, "st") == 0 ||
    my_strcmp(instruction, "and") == 0 || my_strcmp(instruction, "or") == 0 ||
    my_strcmp(instruction, "xor") == 0 || my_strcmp(instruction, "lld") == 0) {
        i = get_coding_bytes_of_value(decimal, i);
    }
    return i;
}

int varia_instruction(int i, char *instruction, int decimal)
{
    if (my_strcmp(instruction, "sti") == 0 ||
    my_strcmp(instruction, "ldi") == 0 ||
    my_strcmp(instruction, "fork") == 0 ||
    my_strcmp(instruction, "lldi") == 0) {
        i = get_coding_bytes_of_value2(decimal, i);
    }
    return i;
}

void recup_live_index(char *ins, int index, robot_t *r)
{
    if (my_strcmp(ins, "live") != 0)
        return;
    index += 4;
    r->live_value = my_strdup(r->hexa[index]);
}

void get_live_value_of_a_robot(robot_t *r)
{
    char *tmp = NULL;
    int *decimal = r->decimal;

    for (int i = 0; r->hexa[i] != NULL; i++) {
        tmp = find_instruction_str(r->hexa[i]);
        if (tmp != NULL) {
            recup_live_index(tmp, i, r);
            i = fixed_instruction(i, tmp);
            i = varia_instruction(i, tmp, decimal[i + 1]);
            i = varia_instruction2(i, tmp, decimal[i + 1]);
        }
    }
}

void get_live_val(all_robot_t *all_robot)
{
    for (int i = 0; i < all_robot->nb_robot; i++)
        get_live_value_of_a_robot(all_robot->robot[i]);
}
