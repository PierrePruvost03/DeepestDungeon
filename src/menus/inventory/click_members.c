/*
** EPITECH PROJECT, 2024
** event_menu_file.c
** File description:
** managing event
*/

#include <stdbool.h>
#include <stdio.h>

#include "my.h"
#include "game.h"
#include "entity.h"
#include "items.h"
#include "inventory.h"

static bool is_on_member(int nb, sfVector2i pos)
{
    sfVector2f delim = {pos.x - MEMBER_POS[nb].x, pos.y - MEMBER_POS[nb].y};

    if (delim.y <= 140 && delim.y >= 0)
        if (delim.x >= 0 && delim.x <= 540)
            return true;
    return false;
}

static void manage_member(display_t *display, entity_t *player,
    int *selection, int k)
{
    if (drag_n_drop_member(display, player, selection, k) == -1)
        selection[0] = k;
}

bool manage_click_members(display_t *display, entity_t *player,
    int *selection, sfVector2i pos)
{
    if (selection[0] != -1 && player->squad[selection[0]] != NULL &&
        player->squad[selection[0]]->id != player->id) {
        if (is_in_hitbox(pos, REMOVE_MEMBER) == true &&
            confirmation(display, player, selection)) {
            destroy_entities(player->squad[selection[0]]);
            player->squad[selection[0]] = NULL;
            selection[0] = -1;
        }
    }
    for (int k = 0; k < NB_ENTITY_SQUAD; k++)
        if (player->squad[k] != NULL && is_on_member(k, pos))
            manage_member(display, player, selection, k);
    return true;
}
