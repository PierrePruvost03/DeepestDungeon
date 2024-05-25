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

bool is_on_item(int nb, sfVector2i pos)
{
    int delim_x = pos.x - (643 + (119 * nb));

    if (delim_x <= 100 && delim_x >= 0)
        if (pos.y - 260 >= 0 && pos.y - 260 <= 100)
            return true;
    return false;
}

static int manage_selection(display_t *display, entity_t *player,
    int *selection, int k)
{
    if (drag_n_drop_item(display, player, selection,
        player->inventory[k]) == 0)
        selection[1] = k;
    else
        selection[1] = -1;
}

bool manage_click_items(display_t *display, entity_t *player,
    int *selection, sfVector2i pos)
{
    sfIntRect rect0 = get_rect(ITEM_SPRITE[0], 0);
    sfIntRect rect2 = get_rect(ITEM_SPRITE[0], 2);
    int id = 0;
    int prev = ITEM_SPRITE[0];

    if (selection[1] != -1)
        prev = ITEM_SPRITE[selection[1]];
    for (int k = 0; k < INVENTORY_SIZE; k++) {
        id = ITEM_SPRITE[player->inventory[k]];
        if (player->inventory[k] != -1 && is_on_item(k, pos)) {
            sfSprite_setTextureRect(display->tab[prev].sprite, rect0);
            sfSprite_setTextureRect(display->tab[id].sprite, rect2);
            manage_selection(display, player, selection, k);
            return true;
        }
    }
    return false;
}

static void check_if_equipped(entity_t *player, int selection)
{
    for (int k = 0; k < NB_ENTITY_SQUAD; k++) {
        if (player->squad[k] != NULL &&
            player->squad[k]->item == player->inventory[selection]) {
            player->squad[k]->item = -1;
        }
    }
}

bool manage_item(display_t *display, entity_t *player,
    int *selection, sfVector2i pos)
{
    if (is_in_hitbox(pos, REM_BUTTON) == true) {
        if (confirmation(display, player, selection) == true) {
            check_if_equipped(player, selection[1]);
            player->inventory[selection[1]] = -1;
            selection[1] = -1;
        }
    }
    return true;
}
