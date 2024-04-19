##
## EPITECH PROJECT, 2024
## Makefile
## File description:
## compile my lib
##

FILES 	=	my/my_str_to_word_arr.c	\
			my/free_arr.c	\

LIB	=	$(FILES:.c=.o)

CPPFLAGS 	=	-I ../include

NAME_LIB	=	libmy.a

all:	init

init:	$(LIB)
	ar rc $(NAME_LIB) $(LIB)

clean:
	rm -f $(LIB)

fclean:	clean
	rm -f $(NAME_LIB)

re: fclean all

.PHONY: all init re clean fclean
