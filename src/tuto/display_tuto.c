/*
** EPITECH PROJECT, 2024
** display_tuto
** File description:
** functions to display during the tuto's loop
*/

#include "game.h"
#include "maps.h"
#include "entity.h"

void display_tuto(dungeon_t *dungeon, display_t *display, entity_t *player,
    pnj_t *pnj)
{
    sfRenderWindow_drawSprite(display->window,
        display->tab[TEST_BACKGROUND].sprite, NULL);
    sfRenderWindow_drawSprite(display->window, dungeon->display->sprite, NULL);
    display_player(display->window, player);
    sfRenderWindow_display(display->window);
    sfRenderWindow_clear(display->window, sfBlack);
}