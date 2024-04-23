/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** setup_dungeon.c
*/
#include "my.h"
#include "maps.h"
#include "statics.h"

#include <stddef.h>
#include <stdlib.h>

static maps_t **setup_maps(void)
{
    maps_t **maps = malloc(sizeof(maps_t *) * DUNGEON_NB_MAPS);
    int random = 0;
    maps_t *old_map = NULL;

    logs(INFO, "Setting up maps...");
    if (maps == NULL) {
        logs(ERROR, "Malloc failed");
        return NULL;
    }
    for (int i = 0; i < DUNGEON_NB_MAPS; ++i) {
        maps[i] = malloc(sizeof(maps_t));
        random = (rand() % NB_MAPS + 1) - 1;
        maps[i]->id_filepath = random;
        maps[i]->id = i;
        maps[i]->map = get_map_from_file(random);
        if (maps[i]->map == NULL)
            return NULL;
        maps[i]->links = setup_empty_links();
    }
    logs(INFO, "Setting up maps OK");
    return maps;
}

dungeon_t *setup_dungeon(void)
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
    logs(INFO, "Setting up dungeon OK");
    return dungeon;
}
