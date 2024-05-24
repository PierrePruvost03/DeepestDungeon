/*
** EPITECH PROJECT, 2024
** pnj
** File description:
** functions to manage_pnj
*/

#include <stdio.h>
#include <stdbool.h>

#include "items.h"
#include "entity.h"
#include "game.h"
#include "combat.h"
#include "my.h"

sfBool next_to_chest(dungeon_t *dungeon, entity_t *player, int x, int y)
{
    if (player->pos[1] + y >= 0 && player->pos[1] + y <= 19 &&
        player->pos[1] + y >= 0 && player->pos[1] + y <= 19) {
        if (ACTUAL_MAP.char_map[player->pos[1] + y][player->pos[0] + x]
            == MAP_CHEST) {
            //ACTUAL_MAP.char_map[player->pos[1] + y][player->pos[0] + x] = ' ';
            return sfTrue;
        }
    }
    return sfFalse;
}

sfBool is_close_to_chest(dungeon_t *dungeon, entity_t *player)
{
    if (next_to_chest(dungeon, player, -1, -1) == sfTrue)
        return sfTrue;
    if (next_to_chest(dungeon, player, -1, 0) == sfTrue)
        return sfTrue;
    if (next_to_chest(dungeon, player, -1, 1) == sfTrue)
        return sfTrue;
    if (next_to_chest(dungeon, player, 0, -1) == sfTrue)
        return sfTrue;
    if (next_to_chest(dungeon, player, 0, 1) == sfTrue)
        return sfTrue;
    if (next_to_chest(dungeon, player, 1, -1) == sfTrue)
        return sfTrue;
    if (next_to_chest(dungeon, player, 1, 0) == sfTrue)
        return sfTrue;
    if (next_to_chest(dungeon, player, 1, 1) == sfTrue)
        return sfTrue;
    return sfFalse;
}

static sfBool have_the_item(int item, int inventory[INVENTORY_SIZE])
{
    for (int i = 0; inventory[i] != -1; i++) {
        if (inventory[i] == item)
            return sfTrue;
    }
    return sfFalse;
}

int coffer_offer(entity_t *player)
{
    int item = get_random_nb(0, NB_ITEMS - 1);

    if (get_random_nb(1, 3) == 2 || have_the_item(item, player->inventory) == sfTrue) {
        printf("that chest was empty...\n");
        return -1;
    }
    printf("that chest was full of %i\n", item);
    return item;
}

static void get_an_item(entity_t *player)
{   int i = 0;

    if (player->inventory[INVENTORY_SIZE - 1] != -1) {
        return;
    }
    for (; player->inventory[i] != -1; i++);
    player->inventory[i] = coffer_offer(player);
    printf("my item is %i at the %i place\n", player->inventory[i], i);
}

void manage_chest(dungeon_t *dungeon, entity_t *player, display_t *display)
{
    if (sfKeyboard_isKeyPressed(sfKeyE) == sfTrue) {
        if (is_close_to_chest(dungeon, player) == sfTrue) {
            printf("wanna have an item?\n");
            get_an_item(player);
        }
    }
}
