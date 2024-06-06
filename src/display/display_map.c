/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** display_map.c
*/

#include "game.h"

void display_map(display_t *display, dungeon_t *dungeon)
{
    sfRenderWindow_drawSprite(display->window,
        dungeon->background.sprite, NULL);
}
