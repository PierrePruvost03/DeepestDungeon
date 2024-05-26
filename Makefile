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
		$(SRC_PATH)/sprites/init.c											\
		$(SRC_PATH)/sprites/destroy.c										\
		$(SRC_PATH)/display/display_game.c									\
		$(SRC_PATH)/display/display_entities.c								\
		$(SRC_PATH)/display/draw_map.c										\
		$(SRC_PATH)/display/get_new_map.c 									\
		$(SRC_PATH)/events/manage_events.c									\
		$(SRC_PATH)/events/manage_player_moves.c							\
		$(SRC_PATH)/events/manage_heal.c									\
		$(SRC_PATH)/events/manage_chests.c									\
		$(SRC_PATH)/map_generation/get_map_from_file.c 						\
		$(SRC_PATH)/map_generation/setup_dungeon.c 							\
		$(SRC_PATH)/map_generation/links_maps.c 							\
		$(SRC_PATH)/game/create_dungeons.c									\
		$(SRC_PATH)/game/create_rooms.c										\
		$(SRC_PATH)/entity_management/setting_entity.c 						\
		$(SRC_PATH)/entity_management/clear_entity.c 						\
		$(SRC_PATH)/entity_management/set_display_entity.c 					\
		$(SRC_PATH)/entity_management/add_entity_to_squad.c 				\
		$(SRC_PATH)/entity_management/move_entity_in_squad.c 				\
		$(SRC_PATH)/entity_management/lvl_up.c 								\
		$(SRC_PATH)/entity_management/pnjs/pnj.c							\
		$(SRC_PATH)/entity_management/pnjs/init_pnjs.c 						\
		$(SRC_PATH)/entity_management/pnjs/add_pnj_to_squad.c   			\
		$(SRC_PATH)/entity_management/pnjs/pnj_utils.c   					\
		$(SRC_PATH)/combat/main_loop.c 										\
		$(SRC_PATH)/combat/create_monster_squad.c 							\
		$(SRC_PATH)/combat/combat_arrival.c 								\
		$(SRC_PATH)/combat/xp_gain.c 										\
		$(SRC_PATH)/combat/close_combat.c 									\
		$(SRC_PATH)/combat/combat_info.c 									\
		$(SRC_PATH)/combat/setup_combat.c 									\
		$(SRC_PATH)/combat/event/main_event.c 								\
		$(SRC_PATH)/combat/event/capacity_event.c 							\
		$(SRC_PATH)/combat/event/turn_management.c							\
		$(SRC_PATH)/combat/displays/display_combat.c 						\
		$(SRC_PATH)/combat/displays/display_damages.c 						\
		$(SRC_PATH)/combat/displays/display_hp_bar.c 						\
		$(SRC_PATH)/combat/displays/display_xp_combat.c 					\
		$(SRC_PATH)/combat/displays/display_stats.c 						\
		$(SRC_PATH)/combat/displays/display_capacities.c 					\
		$(SRC_PATH)/combat/animation/combat_animation.c 					\
		$(SRC_PATH)/combat/capacity/capa_interaction.c 						\
		$(SRC_PATH)/combat/capacity/basics.c 								\
		$(SRC_PATH)/combat/capacity/entity_capa/fire_knight.c 				\
		$(SRC_PATH)/combat/capacity/entity_capa/fire_wizard.c 				\
		$(SRC_PATH)/combat/capacity/entity_capa/kunoichi.c 					\
		$(SRC_PATH)/combat/capacity/entity_capa/lightning_mage.c 			\
		$(SRC_PATH)/combat/capacity/entity_capa/ninja_monk.c 				\
		$(SRC_PATH)/combat/capacity/entity_capa/ninja_peasant.c 			\
		$(SRC_PATH)/combat/capacity/entity_capa/samurai_archer.c 			\
		$(SRC_PATH)/combat/capacity/entity_capa/samurai_commander.c 		\
		$(SRC_PATH)/combat/capacity/entity_capa/samurai.c 					\
		$(SRC_PATH)/combat/capacity/entity_capa/squeleton_archer.c 			\
		$(SRC_PATH)/combat/capacity/entity_capa/squeleton_warrior.c 		\
		$(SRC_PATH)/combat/capacity/entity_capa/squeleton_spear.c	 		\
		$(SRC_PATH)/combat/capacity/entity_capa/wizard_wanderer.c 			\
		$(SRC_PATH)/combat/capacity/entity_capa/karasu_tengu.c 				\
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
		$(SRC_PATH)/sprites/get_rect.c										\
		$(SRC_PATH)/sound/manage_struct.c 									\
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
LDLIBS	=	-L$(SRC_PATH)/lib -lmy $(CSFML_CPL) -lm

## UNIT-TESTS OBJECTS
TESTS   =       -lcriterion --coverage
TEST_NAME =     unit_tests
I 	=	$(CPPFLAGS)
TESTS_FILES =   tests/test.c

## NORMAL MAIN COMPILATION
all: $(NAME)

$(NAME):	$(OBJ)
		$(MAKE) -C $(SRC_PATH)/lib -j
		$(CC) -o $(NAME) $(OBJ) $(LDLIBS)

re:     fclean all

## DEBUG FLAG FOR VALGRIND
debug: CPPFLAGS += -g3
debug: re

## UNIT-TESTS COMPILATION
tests_run: CPPFLAGS += --coverage
tests_run: fclean
	$(MAKE) -C $(SRC_PATH)/lib -j
	$(CC) -o $(TEST_NAME) $(TESTS_FILES) $(SRC) $(LDLIBS) $(TESTS) $(I)
	./$(TEST_NAME)

## CLEANING RULES
clean:
	$(MAKE) clean -C $(SRC_PATH)/lib
	$(RM) -f *.gcno *.gcda
	$(RM) $(OBJ)

fclean: clean
	$(MAKE) fclean -C $(SRC_PATH)/lib
	$(RM) $(TEST_NAME) rpg.log
	$(RM) $(NAME)

.PHONY: all re debug tests_run clean fclean
