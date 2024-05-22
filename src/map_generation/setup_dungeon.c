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

#include "creation.h"
#include "my.h"
#include "maps.h"
#include "statics.h"
#include "entity.h"

static void three_doors_mess(maps_t *map, room_t room)
{
    int number = 0;

    if (room >= ROOM_LEFT_TOP_RIGHT && room <= ROOM_LEFT_TOP_RIGHT_4)
        number = L_T_R;
    if (room >= ROOM_TOP_RIGHT_BOT && room <= ROOM_TOP_RIGHT_BOT_4)
        number = T_R_B;
    if (room >= ROOM_RIGHT_BOT_LEFT && room <= ROOM_RIGHT_BOT_LEFT_4)
        number = R_B_L;
    if (room >= ROOM_BOT_LEFT_TOP && room <= ROOM_BOT_LEFT_TOP_4)
        number = B_L_T;
    if (room == ROOM_ALL)
        number = ALL;
    map->id_filepath = number;
    map->char_map = get_map_from_file(number);
}

static maps_t get_map_from_room(room_t room, int x, int y)
{
    maps_t map;

    map.co_map = (sfVector2i){x, y};
    map.id_filepath = -1;
    map.char_map = NULL;
    if (room == NO_ROOM)
        return map;
    if (room <= TWO_DOOR_END) {
        map.id_filepath = room;
        map.char_map = get_map_from_file(room);
    }
    else
        three_doors_mess(&map, room);
    return map;
}

static int setup_maps(dungeon_t *dungeon)
{
    room_t rooms[21][21];

    generate_room(rooms);
    logs(INFO, "Setting up maps...");
    for (int y = 0; y < SIZE_DUNGEON; y++) {
        for (int x = 0; x < SIZE_DUNGEON; x++) {
            dungeon->maps[y][x] = get_map_from_room(rooms[y][x], x, y);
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
    dungeon->pnjs = setup_pnjs(player);
    logs(SUCCESS, "Setting up dungeon OK");
    return dungeon;
}
