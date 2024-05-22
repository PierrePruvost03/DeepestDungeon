/*
** EPITECH PROJECT, 2024
** tuto_loop
** File description:
** functions to manage tuto's loop
*/

#include "game.h"
#include "maps.h"
#include "entity.h"
#include "combat.h"

void tuto_loop(display_t *display)
{
    entity_t *player = malloc(sizeof(entity_t));
    dungeon_t *dungeon = init_tuto(player);

    while (sfRenderWindow_isOpen(display->window)) {
        event_listener(display, player, dungeon);
        display_tuto(dungeon, display, player);
    }
}