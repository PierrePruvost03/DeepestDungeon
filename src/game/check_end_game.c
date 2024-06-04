/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** gaming boiiiii
*/

#include "game.h"
#include "sprites.h"
#include "statics.h"
#include "my.h"

bool end_of_game(entity_t *player, dungeon_t *dungeon, int run_game)
{
    logs(SUCCESS, "Checking if the player finished the game...");
    if (player->stats->hp + player->mod->hp <= 0) {
        return false;
    }
    if (dungeon->floor > BOSS_TO_WIN) {
        return false;
    }
    logs(SUCCESS, "Oof, they didn't.");
    return run_game;
}
