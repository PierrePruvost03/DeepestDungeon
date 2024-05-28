##
## EPITECH PROJECT, 2024
## Makefile
## File description:
## compile my lib
##

## FILES SOURCES
FILES 	=	my/my_str_to_word_arr.c	\
			my/free_arr.c	\
			my/log_in_file.c \
			my/env_check.c \
			my/len_arr.c \
			my/get_file_in_arr.c \
			my/my_strdup.c 	\
			my/my_strlen.c	\
			my/my_strcmp.c	\

## NORMAL COMPILATION OBJECTS
LIB	=	$(FILES:.c=.o)

## COMMON FLAGS
CPPFLAGS 	=	-I ../../include
NAME_LIB	=	libmy.a

## NORMAL LIB COMPILATION
all:	init

init:	$(LIB)
	ar rc $(NAME_LIB) $(LIB)

re: fclean all

## CLEANING RULES
clean:
	rm -f $(LIB)

fclean:	clean
	rm -f $(NAME_LIB)

.PHONY: all init re clean fclean
