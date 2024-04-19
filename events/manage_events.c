/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** events/manage_events.c
*/

#include "game.h"
#include "sprites.h"

static void manage_keyboard_click(sfRenderWindow *window, sprite_t *sprites,
    player_t *player)
{
    if (sfKeyboard_isKeyPressed(sfKeyZ))
        player->pos[1] -= 1;
    if (sfKeyboard_isKeyPressed(sfKeyS))
        player->pos[1] += 1;
    if (sfKeyboard_isKeyPressed(sfKeyQ))
        player->pos[0] -= 1;
    if (sfKeyboard_isKeyPressed(sfKeyD))
        player->pos[0] += 1;
}

static void manage_mouse_click(sfRenderWindow *window, sprite_t *sprites)
{
    sfVector2i pos = sfMouse_getPositionRenderWindow(window);
}

void event_listener(sfRenderWindow *window, sprite_t *sprites,
    player_t *player)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        if (event.type == sfEvtMouseButtonPressed)
            manage_mouse_click(window, sprites);
        if (event.type == sfEvtKeyPressed)
            manage_keyboard_click(window, sprites, player);
    }
}
