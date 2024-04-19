##
## EPITECH PROJECT, 2023
## Makefile
## File description:
## compile my project
##

SRC     =		./main.c								\
				./my/free_arr.c							\

OBJ     =       $(SRC:.c=.o)

CC      =       gcc

RM      ?=      rm -f

NAME    =		my_rpg

CPPFLAGS        +=      -I include

all:        $(NAME)

$(NAME):    $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LIB)

clean:
	$(RM) $(OBJ)

fclean:	clean
	$(RM) $(NAME)

tests_run:
	$(RM) $(NAME)

re:     fclean all

.PHONY: all clean fclean re
