/*
** EPITECH PROJECT, 2024
** events_tuto
** File description:
** functions to mangage events during tuto
*/

#include "game.h"
#include "combat.h"
#include "sprites.h"
#include "tuto.h"

static void manage_keyboard_click(display_t *display,
    entity_t *player, dungeon_t *dungeon, pnj_t *pnj)
{
    maps_t map = ACTUAL_MAP;

    move_key(player, display, dungeon);
    dungeon->rect.left = player->pos[0] * MAP_SQUARE;
    dungeon->rect.top = player->pos[1] * MAP_SQUARE;
    sfSprite_setTextureRect(dungeon->display->sprite, dungeon->rect);
    if (is_combat_start(dungeon, player) == sfTrue) {
        add_pnj_to_squad(player, pnj);
        combat_loop_tuto(display, player, NO_BOSS, pnj);
        pnj->status_quest = DONE;
    }
}

void event_listener_tuto(display_t *display, entity_t *player,
    dungeon_t *dungeon, pnj_t *pnj)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(display->window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(display->window);
        if (event.type == sfEvtKeyPressed && !sfKeyboard_isKeyPressed(sfKeyE))
            manage_keyboard_click(display, player, dungeon, pnj);
        manage_pnj_tuto(dungeon, player, display, pnj);
    }
}
