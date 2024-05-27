##
## EPITECH PROJECT, 2024
## makefile
## File description:
## noice
##

## FILES SOURCES
MAIN	=	main.c	\


SRC_PATH 	=	./src
SRC	=	$(SRC_PATH)/game/launcher.c											\
		$(SRC_PATH)/game/init_game.c 										\
		$(SRC_PATH)/game/game_loop.c										\
		$(SRC_PATH)/assets_management/sprites/init.c						\
		$(SRC_PATH)/assets_management/sprites/destroy.c						\
		$(SRC_PATH)/assets_management/sprites/get_rect.c					\
		$(SRC_PATH)/assets_management/entity/setting_entity.c 				\
		$(SRC_PATH)/assets_management/entity/clear_entity.c 				\
		$(SRC_PATH)/assets_management/entity/set_display_entity.c 			\
		$(SRC_PATH)/assets_management/entity/add_entity_to_squad.c 			\
		$(SRC_PATH)/assets_management/entity/move_entity_in_squad.c 		\
		$(SRC_PATH)/assets_management/entity/lvl_up.c 						\
		$(SRC_PATH)/assets_management/entity/pnjs/pnj.c						\
		$(SRC_PATH)/assets_management/entity/pnjs/init_pnjs.c 				\
		$(SRC_PATH)/assets_management/entity/pnjs/add_pnj_to_squad.c   		\
		$(SRC_PATH)/assets_management/entity/pnjs/pnj_utils.c   			\
		$(SRC_PATH)/assets_management/sound/manage_struct.c 				\
		$(SRC_PATH)/assets_management/sound/play_sound.c 					\
		$(SRC_PATH)/display/display_game.c									\
		$(SRC_PATH)/display/display_entities.c								\
		$(SRC_PATH)/events/manage_events.c									\
		$(SRC_PATH)/events/manage_player_moves.c							\
		$(SRC_PATH)/events/manage_heal.c									\
		$(SRC_PATH)/events/manage_chests.c									\
		$(SRC_PATH)/map_management/get_map_from_file.c 						\
		$(SRC_PATH)/map_management/setup_dungeon.c 							\
		$(SRC_PATH)/map_management/links_maps.c 							\
		$(SRC_PATH)/map_management/draw_map.c								\
		$(SRC_PATH)/map_management/get_new_map.c 							\
		$(SRC_PATH)/game/create_dungeons.c									\
		$(SRC_PATH)/game/create_rooms.c										\
		$(SRC_PATH)/menus/parameters/loop.c									\
		$(SRC_PATH)/menus/popups/confirm_popup.c							\
		$(SRC_PATH)/menus/popups/upgrade_popup.c							\
		$(SRC_PATH)/menus/inventory/loop.c									\
		$(SRC_PATH)/menus/inventory/click_items.c							\
		$(SRC_PATH)/menus/inventory/click_members.c							\
		$(SRC_PATH)/menus/inventory/drag_n_drop_member.c					\
		$(SRC_PATH)/menus/inventory/drag_n_drop_item.c						\
		$(SRC_PATH)/menus/inventory/drag_n_drop_eq_item.c					\
		$(SRC_PATH)/menus/inventory/display.c								\
		$(SRC_PATH)/menus/inventory/display_squad.c							\
		$(SRC_PATH)/menus/parameters/hero_selection.c						\
		$(SRC_PATH)/menus/parameters/init_menu_sprites.c					\
		$(SRC_PATH)/menus/parameters/help.c									\
		$(SRC_PATH)/game/lobby.c											\
		$(SRC_PATH)/utils.c													\
		$(SRC_PATH)/tuto/init_tuto.c 										\
		$(SRC_PATH)/tuto/tuto_loop.c 										\
		$(SRC_PATH)/tuto/events_tuto.c 										\
		$(SRC_PATH)/tuto/display_tuto.c 									\
		$(SRC_PATH)/tuto/manage_dialogue.c 									\
		$(SRC_PATH)/tuto/combat_tuto.c 										\
		$(SRC_PATH)/saves/load_save.c 										\
		$(SRC_PATH)/saves/save_game.c 										\

## NORMAL COMPILATION OBJECTS
OBJ	=	$(SRC:.c=.o) $(MAIN:.c=.o)
NAME	=	my_rpg

## COMMON FLAGS
CSFML_CPL	=	-lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio
CPPFLAGS =	-I include

## LIBS
MY_LIBS	=	-L$(SRC_PATH)/mylib -lmy
COMBAT_LIBS	=	-L$(SRC_PATH)/combat -lcombat -lcapa
ASSET_LIBS	=	-L$(SRC_PATH)/assets_management -lassets
LDLIBS 	=	$(MY_LIBS) $(COMBAT_LIBS) $(ASSET_LIBS) $(CSFML_CPL) -lm

## UNIT-TESTS OBJECTS
TESTS   =       -lcriterion --coverage
TEST_NAME =     unit_tests
I 	=	$(CPPFLAGS)
TESTS_FILES =   tests/test.c

## NORMAL MAIN COMPILATION
all: $(NAME)

$(NAME):	$(OBJ)
		$(MAKE) -C $(SRC_PATH)/mylib -j
		$(MAKE) -C $(SRC_PATH)/assets_management -j
		$(MAKE) -C $(SRC_PATH)/combat -j
		$(CC) -o $(NAME) $(OBJ) $(LDLIBS)

re:     fclean all

## DEBUG FLAG FOR VALGRIND
debug: CPPFLAGS += -g3
debug: re

## UNIT-TESTS COMPILATION
tests_run: CPPFLAGS += --coverage
tests_run: fclean
	$(MAKE) -C $(SRC_PATH)/mylib -j
	$(MAKE) -C $(SRC_PATH)/assets_management -j
	$(MAKE) -C $(SRC_PATH)/combat -j
	$(CC) -o $(TEST_NAME) $(TESTS_FILES) $(SRC) $(LDLIBS) $(TESTS) $(I)
	./$(TEST_NAME)

## CLEANING RULES
clean:
	$(MAKE) clean -C $(SRC_PATH)/combat
	$(MAKE) clean -C $(SRC_PATH)/assets_management
	$(MAKE) clean -C $(SRC_PATH)/mylib
	$(RM) -f *.gcno *.gcda
	$(RM) $(OBJ)

fclean: clean
	$(MAKE) fclean -C $(SRC_PATH)/combat
	$(MAKE) fclean -C $(SRC_PATH)/assets_management
	$(MAKE) fclean -C $(SRC_PATH)/mylib
	$(RM) $(TEST_NAME) rpg.log
	$(RM) $(NAME)

.PHONY: all re debug tests_run clean fclean
