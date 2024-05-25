/*
** EPITECH PROJECT, 2024
** pnj
** File description:
** functions to manage_pnj
*/

#include <stdio.h>
#include <stdbool.h>

#include "entity.h"
#include "game.h"
#include "combat.h"
#include "my.h"

sfBool next_to_heal(dungeon_t *dungeon, entity_t *player, int x, int y)
{
    if (player->pos[1] + y >= 0 && player->pos[1] + y <= 19 &&
        player->pos[1] + y >= 0 && player->pos[1] + y <= 19) {
        if (ACTUAL_MAP.char_map[player->pos[1] + y][player->pos[0] + x]
            == MAP_HEAL) {
            ACTUAL_MAP.char_map[player->pos[1] + y][player->pos[0] + x] = ' ';
            return sfTrue;
        }
    }
    return sfFalse;
}

sfBool is_close_to_heal(dungeon_t *dungeon, entity_t *player)
{
    if (next_to_heal(dungeon, player, -1, -1) == sfTrue)
        return sfTrue;
    if (next_to_heal(dungeon, player, -1, 0) == sfTrue)
        return sfTrue;
    if (next_to_heal(dungeon, player, -1, 1) == sfTrue)
        return sfTrue;
    if (next_to_heal(dungeon, player, 0, -1) == sfTrue)
        return sfTrue;
    if (next_to_heal(dungeon, player, 0, 1) == sfTrue)
        return sfTrue;
    if (next_to_heal(dungeon, player, 1, -1) == sfTrue)
        return sfTrue;
    if (next_to_heal(dungeon, player, 1, 0) == sfTrue)
        return sfTrue;
    if (next_to_heal(dungeon, player, 1, 1) == sfTrue)
        return sfTrue;
    return sfFalse;
}

static void check_max(entity_t *player)
{
    if (player->mod->HP > 0)
        player->mod->HP = 0;
}

static void heal_main_player(entity_t *player)
{
    int max_heal = 0;

    for (int i = 0; i < 4; i++) {
        if (player->squad[i] != NULL) {
            max_heal = player->squad[i]->stats->HP / 5;
            player->squad[i]->mod->HP += max_heal;
            printf("healling of %i hp on %i, depending of %i\n", max_heal, player->squad[i]->stats->HP, player->squad[i]->mod->HP);
            check_max(player->squad[i]);
        }
    }
}

void manage_heal(dungeon_t *dungeon, entity_t *player, display_t *display)
{
    if (sfKeyboard_isKeyPressed(sfKeyE) == sfTrue) {
        if (is_close_to_heal(dungeon, player) == sfTrue) {
            printf("wanna heal?\n");
            heal_main_player(player);
        }
    }
}
