##
## EPITECH PROJECT, 2024
## makefile
## File description:
## COMBAT MAKEFILE
##

## FILES SOURCES

SRC	=			./main_loop.c 										\
				./create_monster_squad.c 							\
				./combat_arrival.c 									\
				./xp_gain.c 										\
				./close_combat.c 									\
				./combat_info.c 									\
				./setup_combat.c 									\
				./event/main_event.c 								\
				./event/capacity_event.c 							\
				./event/turn_management.c							\
				./displays/display_combat.c 						\
				./displays/display_damages.c 						\
				./displays/display_hp_bar.c 						\
				./displays/display_xp_combat.c 						\
				./displays/display_stats.c 							\
				./displays/display_capacities.c 					\
				./animation/combat_animation.c 						\
				./capacity/capa_interaction.c 						\
				./capacity/basics.c 								\

## NORMAL COMPILATION OBJECTS
LIB	=	$(SRC:.c=.o)

## COMMON FLAGS
CPPFLAGS 	=	-I ../../include
LIBS	=	-L./capacity -lcapa
NAME_LIB	=	libcombat.a

## NORMAL MAIN COMPILATION
all:	init

init:	$(LIB)
	$(MAKE) -C ./capacity -j
	ar rc $(NAME_LIB) $(LIB)

re: fclean all

## CLEANING RULES
clean:
	$(MAKE) clean -C ./capacity
	rm -f $(LIB)

fclean:	clean
	$(MAKE) fclean -C ./capacity
	rm -f $(NAME_LIB)

.PHONY: all init re clean fclean
