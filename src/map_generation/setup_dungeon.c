/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** setup_dungeon.c
*/

#include <stddef.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>

#include "my.h"
#include "maps.h"
#include "statics.h"
#include "entity.h"

static int setup_maps(dungeon_t *dungeon)
{
    int random = 0;

    logs(INFO, "Setting up maps...");
    for (int y = 0; y < SIZE_DUNGEON; ++y) {
        for (int x = 0; x < SIZE_DUNGEON; ++x) {
            random = (arc4random() % NB_MAPS);
            dungeon->maps[y][x].id_filepath = random;
            dungeon->maps[y][x].map = get_map_from_file(random);
        }
    }
    logs(SUCCESS, "Setting up maps OK");
    return SUCCESS;
}

dungeon_t *setup_dungeon(entity_t *player)
{
    dungeon_t *dungeon = NULL;

    logs(INFO, "Setting up dungeon...");
    dungeon = malloc(sizeof(dungeon_t));
    if (dungeon == NULL) {
        logs(ERROR, "Malloc failed");
        return NULL;
    }
    dungeon->floor = 0;
    dungeon->co_map = (sfVector2i){10, 10};
    if (setup_maps(dungeon) == ERROR)
        return NULL;
    if (setup_links_map(dungeon->maps) == 1)
        return NULL;
    dungeon->id_actuall_map = 0;
    dungeon->pnjs = setup_pnjs(player);
    logs(SUCCESS, "Setting up dungeon OK");
    return dungeon;
}
