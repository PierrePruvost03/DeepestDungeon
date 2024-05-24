/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** events/manage_events.c
*/

#include "game.h"
#include "combat.h"
#include "sprites.h"

static void manage_keyboard_click(display_t *display,
    entity_t *player, dungeon_t *dungeon)
{
    maps_t map = ACTUAL_MAP;

    if (sfKeyboard_isKeyPressed(sfKeyEscape))
        parameters(display);
    if (sfKeyboard_isKeyPressed(sfKeyTab)) {
        usleep(100000);
        inventory(display, player);
    }
    move_key(player, display, dungeon);
    dungeon->rect.left = player->pos[0] * MAP_SQUARE;
    dungeon->rect.top = player->pos[1] * MAP_SQUARE;
    if (is_combat_start(dungeon, player) == sfTrue) {
        sfMusic_pause(display->sounds[BG_MUSIC_WAV]);
        combat_loop(display, player, NO_BOSS);
        sfMusic_play(display->sounds[BG_MUSIC_WAV]);
    }
    sfSprite_setTextureRect(dungeon->display->sprite, dungeon->rect);
}

static void manage_mouse_click(display_t *display)
{
    sfVector2i pos = sfMouse_getPositionRenderWindow(display->window);
}

void event_listener(display_t *display, entity_t *player, dungeon_t *dungeon)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(display->window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(display->window);
        if (event.type == sfEvtMouseButtonPressed)
            manage_mouse_click(display);
        if (event.type == sfEvtKeyPressed)
            manage_keyboard_click(display, player, dungeon);
        manage_pnj(dungeon, player, display);
    }
}
