/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** links_maps.c
*/
#include "maps.h"
#include "my.h"
#include "statics.h"

#include <string.h>
#include <stdlib.h>

static int nb_char_in_line(char *line, char c)
{
    int nb_char = 0;

    for (int i = 0; line[i] != '\0'; ++i)
        if (line[i] == c)
            nb_char += 1;
    return nb_char;
}

static int get_nb_door_map(char **maps)
{
    int nb_door = 0;

    for (int x = 0; maps[x] != NULL; ++x)
        nb_door = nb_char_in_line(maps[x], 'D');
    return nb_door;
}
/*
static void set_link_map(maps_t *map1, maps_t *map2)
{
    map1->links[map2->id] = map2;
    map2->links[map1->id] = map1;
}

int setup_links_map(maps_t **maps)
{
    int nb_door = -1;

    logs(INFO, "Setting up links between maps...");
    for (int i = 0; i < NB_MAPS_LEVEL - 1; ++i) {
        set_link_map(maps[i], maps[i + 1]);
    }
    logs(SUCCESS, "Setting up links between maps OK");
    return 0;
}

maps_t **setup_empty_links(void)
{
    maps_t **links = malloc(sizeof(maps_t *) * NB_MAPS_LEVEL);

    for (int i = 0; i < NB_MAPS_LEVEL; ++i)
        links[i] = NULL;
    return links;
}
*/