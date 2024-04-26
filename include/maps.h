/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** maps.h
*/
#include "sprites.h"

#ifndef MAPS_H_
    #define MAPS_H_

//////////////// STATICS MAP READ ////////////////

//Map display utils
    #define MAP_SQUARE 50
    #define MAP_VISIBLE_X 1920
    #define MAP_VISIBLE_Y 1080

//Reading map char
    #define MAP_PNJ 'P'
    #define MAP_CHEST 'C'
    #define MAP_MONSTER 'M'
    #define MAP_BOSS 'B'
    #define MAP_DOOR 'D'
    #define MAP_WALL 'X'
    #define MAP_FLOOR ' '

static char *MAPS_FILEPATH[] = {
    "assets/battle_maps/boss/boss1.txt",
    "assets/battle_maps/one_door/map1.txt",
    "assets/battle_maps/one_door/map2.txt",
    "assets/battle_maps/one_door/map3.txt",
    "assets/battle_maps/two_door/map1.txt",
    "assets/battle_maps/two_door/map2.txt",
    "assets/battle_maps/three_door/map1.txt",
    "assets/battle_maps/three_door/map2.txt"
};
//Number of maps
static const int NB_MAPS = sizeof(MAPS_FILEPATH) / sizeof(char *);



//////////////// STATICS BACKGROUND ////////////////

//Assets display
    #define BG_FILEPATH "assets/battle_maps/background/Tiles.txt"

enum bg_assets {
    ROCK_WALL,
    ROCK_GROUND
};

static sfIntRect MAP_BG_ASSETS[] = {
    {0, 0, 50, 50},
    {0, 50, 50, 50}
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
    int id_actuall_map;
    sfIntRect rect;
    sprite_t *display;
    maps_t **maps;
} dungeon_t;

//////////////// FUNCTION ////////////////

char **get_map_from_file(int map_enum);
dungeon_t *setup_dungeon(void);
maps_t **setup_empty_links(void);
int setup_links_map(maps_t **maps);

#endif
