/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** game/gameloop.c
*/

#include "game.h"
#include "sprites.h"
#include "statics.h"

int game(sfRenderWindow *window, sprite_t *sprites, player_t *player)
{
    if (!window)
        return 84;
    while (sfRenderWindow_isOpen(window)) {
        event_listener(window, sprites, player);
        display(window, sprites);
        sfRenderWindow_display(window);
        sfRenderWindow_clear(window, sfBlack);
    }
    return 0;
}
