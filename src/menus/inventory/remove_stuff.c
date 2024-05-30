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

void remove_stats(entity_t *player, int id, int dest)
{
    player->squad[dest]->mod->HP += ITEM_STATS[id].HP;
    player->squad[dest]->stats->HP -= ITEM_STATS[id].HP;
    player->squad[dest]->stats->ATK -= ITEM_STATS[id].ATK;
    player->squad[dest]->stats->SPD -= ITEM_STATS[id].SPD;
    player->squad[dest]->stats->PRE -= ITEM_STATS[id].PRE;
    player->squad[dest]->stats->PRO -= ITEM_STATS[id].PRO;
    player->squad[dest]->stats->CRT -= ITEM_STATS[id].CRT;
}

static void seek_for_item(entity_t *player, int *selection, int member)
{
    int item = player->inventory[selection[ITEM_SELECT]];

    for (int k = 0; k < NB_ITEMS_MEMBER; k++) {
        if (item == player->squad[member]->items[k]) {
            player->squad[member]->items[k] = EMPTY;
            remove_stats(player, item, member);
        }
    }
}

void remove_item(entity_t *player, int *selection)
{
    int item = player->inventory[selection[ITEM_SELECT]];

   for (int k = 0; k < NB_ENTITY_SQUAD; k++) {
        if (player->squad[k] != NULL) {
            seek_for_item(player, selection, k);
        }
    }
}
