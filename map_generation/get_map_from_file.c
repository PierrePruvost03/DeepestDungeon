/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** get_map_from_file.c
*/
#include <stdio.h>
#include "maps.h"

char **get_map_from_file(int map_enum)
{
    FILE *stream = NULL;
    char **map = NULL;

    stream = fopen(MAPS_FILEPATH[map_enum], "r");
    fclose(stream);
    return map;
}
