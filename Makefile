##
## EPITECH PROJECT, 2024
## makefile
## File description:
## noice
##

## FILES SOURCES
MAIN	=	main.c	\

SRC	=	game/launcher.c								\
		game/game_loop.c							\
		sprites/init.c								\
		sprites/destroy.c							\
		display/display_game.c						\
		events/manage_events.c						\
		map_generation/get_map_from_file.c 			\
		map_generation/setup_dungeon.c 				\
		map_generation/links_maps.c 				\
		entity_management/setting_entity.c 			\
		entity_management/set_display_entity.c 		\
		entity_management/add_entity_to_squad.c 	\
		combat/main_loop.c 							\
		combat/event/main_event.c 					\
		combat/setup_combat.c 						\
		combat/display_combat.c 					\
		combat/animation/idle_animation.c 			\

## NORMAL COMPILATION OBJECTS
OBJ	=	$(SRC:.c=.o) $(MAIN:.c=.o)
NAME	=	my_rpg

## COMMON FLAGS
CPPFLAGS =	-I include
LDLIBS	=	-Llib -lmy -lcsfml-graphics -lcsfml-window -lcsfml-system -lm

## UNIT-TESTS OBJECTS
TESTS   =       -lcriterion --coverage
TEST_NAME =     unit_tests
I 	=	$(CPPFLAGS)
TESTS_FILES =   tests/test.c

## NORMAL MAIN COMPILATION
all: $(NAME)

$(NAME):	$(OBJ)
		$(MAKE) -C lib -j
		$(CC) -o $(NAME) $(OBJ) $(LDLIBS)

re:     fclean all

## DEBUG FLAG FOR VALGRIND
debug: CPPFLAGS += -g3
debug: re

## UNIT-TESTS COMPILATION
tests_run: CPPFLAGS += --coverage
tests_run: fclean
	$(MAKE) -C lib -j
	$(CC) -o $(TEST_NAME) $(TESTS_FILES) $(SRC) $(LDLIBS) $(TESTS) $(I)
	./$(TEST_NAME)

## CLEANING RULES
clean:
	$(MAKE) clean -C lib
	$(RM) -f *.gcno *.gcda
	$(RM) $(OBJ)

fclean: clean
	$(MAKE) fclean -C lib
	$(RM) $(TEST_NAME) rpg.log
	$(RM) $(NAME)

.PHONY: all re debug tests_run clean fclean
