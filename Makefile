##
## EPITECH PROJECT, 2023
## Makefile
## File description:
## bs my_ls
##

SRC	=	./lib/my_printf/base_convertion.c			\
		./lib/my_printf/call_flag.c					\
		./lib/my_printf/float.c						\
		./lib/my_printf/my_put_nbr.c				\
		./lib/my_printf/my_putchar.c				\
		./lib/my_printf/my_putstr.c					\
		./lib/my_printf/my_strcpy.c					\
		./lib/my_printf/my_strlen.c					\
		./lib/my_strdup.c							\
		./lib/my_printf/scientific_notation.c   	\
		./lib/my_printf/my_printf.c					\
		./lib/my_str_to_word_array.c				\
		./lib/my_show_word_array.c					\
		./lib/my_putstr_error.c						\
		./lib/my_strcmp.c							\
		./lib/my_getnbr.c							\
		./lib/my_revstr.c							\
		./lib/my_strcat.c							\
		./lib/hexa_to_decimal.c						\
		./lib/str_to_word_array.c					\
		./src/init_robot_cmd.c						\
		./src/decimal_to_hexa.c						\
		./src/conversion.c							\
		./src/corewar.c								\
		./src/parsing_av.c							\
		./src/init_arena.c							\
		./src/get_instruction.c						\
		./src/cycle_gestion.c						\
		./src/save_live.c							\
		./src/exec_instruction2.c					\
		./src/exec_instruction.c					\
		./src/error_handling.c						\

OBJ	=	$(SRC:.c=.o)

NAME	=	corewar

all:	$(NAME)

CFLAGS	=	-g

all:	$(NAME)

$(NAME):	$(OBJ)
	gcc -g -o $(NAME) $(OBJ) $(CLIB)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re:	fclean all
