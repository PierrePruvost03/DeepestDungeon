/*
** EPITECH PROJECT, 2024
** display_tuto
** File description:
** functions to display during the tuto's loop
*/

#include "game.h"
#include "maps.h"
#include "entity.h"

void display_tuto(dungeon_t *dungeon, display_t *display, entity_t *player)
{
    sfRenderWindow_drawSprite(display->window, dungeon->display->sprite, NULL);
    dungeon->pnjs[0]->rect = display_entity(display->window,
        dungeon->pnjs[0]->clock,
        dungeon->pnjs[0]->display[EXPLO_STATE], dungeon->pnjs[0]->rect);
    printf("pnj: 0: %i, 1: %i\n", dungeon->pnjs[0]->pos[0], dungeon->pnjs[0]->pos[1]);
    player->rect = display_entity(display->window, player->clock,
        player->display[EXPLO_STATE], player->rect);
    sfRenderWindow_display(display->window);
    sfRenderWindow_clear(display->window, sfBlack);
}
