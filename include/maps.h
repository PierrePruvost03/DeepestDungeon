/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** maps.h
*/

#ifndef MAPS_H_
    #define MAPS_H_

//////////////// STATICS ////////////////

    #define NB_MAPS 3

enum MAPS_ENUM {
    MAP_1,
    MAP_2,
    MAP_3
};

static char *MAPS_FILEPATH[] = {
    "assets/battle_maps/map1",
    "assets/battle_maps/map2",
    "assets/battle_maps/map3"
};

//////////////// STRUCTURE ////////////////

typedef struct maps_s {
    int id;
    int id_filepath;
    char **map;
    struct maps_s **links;
} maps_t;

typedef struct dungeon_s {
    int floor;
    maps_t **maps;
} dungeon_t;

//////////////// FUNCTION ////////////////

char **get_map_from_file(int map_enum);
dungeon_t *setup_dungeon(void);
maps_t **setup_empty_links(void);
int setup_links_map(maps_t **maps);

#endif
