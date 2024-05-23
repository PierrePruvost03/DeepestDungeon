/*
** EPITECH PROJECT, 2024
** tuto_loop
** File description:
** functions to manage tuto's loop
*/

#include "tuto.h"
#include "game.h"
#include "maps.h"
#include "entity.h"
#include "combat.h"

void tuto_loop(display_t *display)
{
    entity_t *player = setting_entity_from_file(FIRE_KNIGHT);
    dungeon_t *dungeon = init_tuto(player);
    pnj_t *pnj = dungeon->pnjs[0];

    while (sfRenderWindow_isOpen(display->window) &&
        pnj->status_quest == NOT_DONE) {
        event_listener_tuto(display, player, dungeon, pnj);
        display_tuto(dungeon, display, player);
    }
}
