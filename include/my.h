/*
** EPITECH PROJECT, 2023
** my_h
** File description:
** my_h
*/

#include <stdarg.h>
#include "robot.h"

#ifndef MY_H_
    #define MY_H_

int error_handling_parsing(int nb_robot, char **av, int ac);
int hexa_to_decimal_4(char *hexa);
void exec_instruction2(char *cmd, all_robot_t *all_robot, int i, int read_i);
char *add_zero_bin(char *binari);
int zjmp_instruction(char *instruction, int i, char *arena);
void exec_instruction(char *cmd, all_robot_t *all_robot, int i, int read_i);
int hexa_to_decimal(char *hexa);
void boucle(all_robot_t *all_robot);
char **my_str_to_word_array(char *str);
int get_instruction(all_robot_t *all_robot, int i_robot);
char *my_strcat(char *dest, char const *src);
int my_show_word_array(char *const *tab);
int get_robot(int ac, char **av, all_robot_t *all_robot);
char *convert_hexa(char *nb_str);
int my_getnbr(char const *str);
char *convert_binari(int nb);
char *my_revstr(char *str);
void call_flag(const char *format, int b, va_list list);
void call_flag2(const char *format, int b, va_list list);
int my_strcmp(char *s1, char *s2);
char *my_strdup(char *str);
int my_printf(const char *format, ...);
static long put_nbr_my(unsigned long nb);
static int str_int(int a);
void octal(unsigned int i);
void hexa_capital(unsigned int i);
void hexa_tiny(unsigned int i);
void u_unsigned(long n);
long my_put_nbr(long nb);
void my_putchar(char c);
int my_putstr(char const *str);
char *my_strcpy(char *dest, char const *src);
int my_strlen(char *str);
void float_dis(double n);
void secondaire(double temp1);
void scientific_notation_tiny(double n);
void tiny(int count);
void scientific_notation_capital(double n);
void capital(int count);
int my_printf(const char *format, ...);
char **str_word_array(char *str, char separateur);
void or_instruction(all_robot_t *all_robot, int i_robot, int i);
void xor_instruction(all_robot_t *all_robot, int i_robot, int i);
int arena_hexa_to_decimal(int i1, int i2, char *arena);
int in_memory(int i);
int is_register(int i);
#endif /* MY_H_ */
