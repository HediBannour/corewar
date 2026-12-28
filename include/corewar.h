/*
** EPITECH PROJECT, 2023
** my_h
** File description:
** my_h
*/

#ifndef COREWAR_H_
    #define COREWAR_H_

typedef struct corewar_s {
    int *decimal;
    char **deci_char;
    char **hexa;
    int size_decimal;
}corewar_t;

int my_strcmp(char *s1, char *s2);
int my_strncmp(char *, char *, int);
char *my_strdup(char *src);
corewar_t *get_champion_info(char *filename);
char **found_and_save_all_the_cmd(char *str);
char **decimal_to_hexadecimal(robot_t *robot);
int nb_len(int nb);
char *inverse_str(char *str);
char *decimal(int nbr);
void save_all_robot_instruction(all_robot_t *all_robot);

#endif /* COREWAR_H_ */
