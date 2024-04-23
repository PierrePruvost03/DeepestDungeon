/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** game/gameloop.c
*/

#include "game.h"
#include "sprites.h"
#include "statics.h"
#include "maps.h"
#include "my.h"

int game(sfRenderWindow *window, sprite_t *sprites, entity_t *player)
{
    dungeon_t *dungeon = setup_dungeon();

    if (!window || dungeon == NULL)
        return 84;
    while (sfRenderWindow_isOpen(window)) {
        event_listener(window, sprites, player);
        display(window, sprites);
        sfRenderWindow_display(window);
        sfRenderWindow_clear(window, sfBlack);
    }
    return 0;
}
