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
				./capacity/entity_capa/fire_knight.c 				\
				./capacity/entity_capa/fire_wizard.c 				\
				./capacity/entity_capa/kunoichi.c 					\
				./capacity/entity_capa/lightning_mage.c 			\
				./capacity/entity_capa/ninja_monk.c 				\
				./capacity/entity_capa/ninja_peasant.c 				\
				./capacity/entity_capa/samurai_archer.c 			\
				./capacity/entity_capa/samurai_commander.c 			\
				./capacity/entity_capa/samurai.c 					\
				./capacity/entity_capa/squeleton_archer.c 			\
				./capacity/entity_capa/squeleton_warrior.c 			\
				./capacity/entity_capa/squeleton_spear.c	 		\
				./capacity/entity_capa/wizard_wanderer.c 			\
				./capacity/entity_capa/karasu_tengu.c 				\

## NORMAL COMPILATION OBJECTS
LIB	=	$(SRC:.c=.o)

## COMMON FLAGS
CPPFLAGS 	=	-I ../../include
NAME_LIB	=	libcombat.a

## NORMAL MAIN COMPILATION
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