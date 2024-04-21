/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** maps.h
*/

#ifndef MAPS_H_
    #define MAPS_H_

//////////////// ENUM ////////////////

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

//////////////// FUNCTION ////////////////
char **get_map_from_file(int map_enum);

#endif
