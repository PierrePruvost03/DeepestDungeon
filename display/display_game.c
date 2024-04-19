/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** display/display_game.c
*/

#include "game.h"

void display(sfRenderWindow *window, sprite_t *sprites)
{
    sfRenderWindow_drawSprite(window, sprites[TEST_BACKGROUND].sprite, NULL);
}
