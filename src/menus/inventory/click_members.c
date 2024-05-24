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

    if (delim.y <= MEMBER_SIZE.y && delim.y >= 0)
        if (delim.x >= 0 && delim.x <= MEMBER_SIZE.x)
            return true;
    return false;
}

static bool is_on_eq_item(sfVector2i pos, int nb)
{
    int resx = pos.x - (int)(MEMBER_POS[nb].x + ITEM_OFST.x);
    int resy = pos.y - (int)(MEMBER_POS[nb].y + ITEM_OFST.y);

    if (resx <= 50 && resx >= 0)
        if (resy <= 50 && resy >= 0)
        return true;
    return false;
}

static void manage_member(display_t *display, entity_t *player,
    int *selection, int k)
{
    sfVector2i pos = sfMouse_getPosition((sfWindow *)display->window);

    if (player->squad[k]->item != -1 && is_on_eq_item(pos, k) == true) {
        drag_n_drop_eq_item(display, player, selection, k);
        return;
    }
    if (is_on_member(k, pos) == true) {
        selection[0] = k;
        if (drag_n_drop_member(display, player, selection, k) != 0)
            selection[0] = -1;
    }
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
        if (player->squad[k] != NULL)
            manage_member(display, player, selection, k);
    return true;
}

void manage_eq_item_hover(display_t *display, entity_t *player,
    int nb, int *selection)
{
    sfVector2i pos = sfMouse_getPosition((sfWindow *)display->window);
    int id = ITEM_SPRITE[player->squad[nb]->item];
    sfIntRect rect;

    if (player->squad[nb]->item == player->inventory[selection[1]])
        return;
    if (is_on_eq_item(pos, nb) == true) {
        rect = get_rect(id, 1);
        sfSprite_setTextureRect(display->tab[id].sprite, rect);
    } else {
        rect = get_rect(id, 0);
        sfSprite_setTextureRect(display->tab[id].sprite, rect);
    }
}
