/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** events/manage_events.c
*/

#include "game.h"
#include "sprites.h"

static void manage_keyboard_click(sfRenderWindow *window, sprite_t *sprites,
    entity_t *player, dungeon_t *dungeon)
{
    if (sfKeyboard_isKeyPressed(sfKeyZ))
        if (player->pos[1] > 0)
            player->pos[1] -= 1;
    if (sfKeyboard_isKeyPressed(sfKeyS))
        if (player->pos[1] < 19)
            player->pos[1] += 1;
    if (sfKeyboard_isKeyPressed(sfKeyQ))
        if (player->pos[0] > 0)
            player->pos[0] -= 1;
    if (sfKeyboard_isKeyPressed(sfKeyD))
        if (player->pos[0] < 19)
            player->pos[0] += 1;
    //Set visible screen
    dungeon->rect.left = player->pos[0] * MAP_SQUARE;
    dungeon->rect.top = player->pos[1] * MAP_SQUARE;
    sfSprite_setTextureRect(dungeon->display->sprite, dungeon->rect);
}

static void manage_mouse_click(sfRenderWindow *window, sprite_t *sprites)
{
    sfVector2i pos = sfMouse_getPositionRenderWindow(window);
}

void event_listener(sfRenderWindow *window, sprite_t *sprites,
    entity_t *player, dungeon_t *dungeon)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        if (event.type == sfEvtMouseButtonPressed)
            manage_mouse_click(window, sprites);
        if (event.type == sfEvtKeyPressed)
            manage_keyboard_click(window, sprites, player, dungeon);
    }
}
