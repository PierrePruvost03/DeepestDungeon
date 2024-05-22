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

static maps_t **setup_maps(void)
{
    maps_t **maps = malloc(sizeof(maps_t *) * NB_MAPS_LEVEL);
    int random = 0;

    logs(INFO, "Setting up maps...");
    if (maps == NULL) {
        logs(ERROR, "Malloc failed");
        return NULL;
    }
    for (int i = 0; i < NB_MAPS_LEVEL; ++i) {
        maps[i] = malloc(sizeof(maps_t));
        random = (arc4random() % NB_MAPS + 1) - 1;
        maps[i]->id_filepath = random;
        maps[i]->id = i;
        maps[i]->map = get_map_from_file(random);
        if (maps[i]->map == NULL)
            return NULL;
        maps[i]->links = setup_empty_links();
    }
    logs(SUCCESS, "Setting up maps OK");
    return maps;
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
    dungeon->maps = setup_maps();
    if (dungeon->maps == NULL) {
        logs(ERROR, "Could not link maps to dungeon");
        return NULL;
    }
    if (setup_links_map(dungeon->maps) == 1)
        return NULL;
    dungeon->id_actuall_map = 0;
    dungeon->pnjs = setup_pnjs(player);
    logs(SUCCESS, "Setting up dungeon OK");
    return dungeon;
}
