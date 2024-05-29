/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** save_game.c
*/

#include "game.h"
#include "my.h"
#include <stdio.h>

int save_game_in_file(dungeon_t *dungeon, entity_t *player)
{
    FILE *stream = 0;

    return 0;
    logs(INFO, "Saving game in file...");
    stream = fopen(SAVE_FILEPATH, "w");
    if (!dungeon || !player) {
        fwrite(&dungeon, sizeof(dungeon_t), 1, stream);
        fwrite(&player, sizeof(entity_t), 1, stream);
    } else {
        fclose(stream);
        logs(ERROR, "Could not save the game");
        return 84;
    }
    logs(SUCCESS, "Game saved OK");
    fclose(stream);
    return 0;
}
