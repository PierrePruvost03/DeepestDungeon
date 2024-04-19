/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** get_map_from_file.c
*/
#include <stdio.h>
#include "maps.h"

static int get_length_y_from_file(char const *filepath)
{
    FILE *stream = fopen(filepath, "r");
    int nb_lines = 0;
    char *line = NULL;
    size_t size;

    if (stream == NULL)
        return -1;
    while (getline(&line, &size, stream) != -1)
        nb_lines += 1;
    fclose(stream);
    return nb_lines;
}

static char **read_file(FILE *stream, int length_y)
{
    char **map = malloc(sizeof(char *) * (length_y + 1));
    char *line = NULL;
    size_t size;

    for (int i = 0; getline(&line, &size, stream) != -1; ++i) {
        if (is_wrong_line(line) == 0)
            return NULL;
        map[i] = strdup(line);
    }
    map[length_y] = NULL;
    return map;
}

char **get_map_from_file(int map_enum)
{
    FILE *stream = NULL;
    char **map = NULL;
    int length_y = get_length_y_from_file(MAPS_FILEPATH[map_enum]);

    stream = fopen(MAPS_FILEPATH[map_enum], "r");
    if (stream == NULL || length_y <= 0)
        return NULL;
    map = read_file(stream, length_y);
    fclose(stream);
    if (map == NULL) {
        perror("ERROR: Wrong file reading map\n");
        return NULL;
    }
    return map;
}
