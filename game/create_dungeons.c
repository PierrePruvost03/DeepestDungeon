/*
** EPITECH PROJECT, 2024
** create_dungeons
** File description:
** functions to create the whole dungeon
*/

#include <stdio.h>
#include "../include/creation.h"

static void set_empty_map(room_t rooms[21][21])
{
    for (size_t i = 0; i <= 20; i++) {
        for (size_t j = 0; j <= 20; j++) {
            rooms[i][j] = NO_ROOM;
        }
    }
}

static void algo(void)
{
    room_t rooms[21][21];

    set_empty_map(rooms);
    for (size_t i = 0; i <= 20; i++) {
        for (size_t j = 0; j <= 20; j++) {
            printf("[%d]", rooms[i][j]);
        }
        printf("\n");
    }
}

void main(void)
{
    algo();
}

/*dungeon_t *create_dungeon(void)
{
    dungeon_t *dungeon = malloc(sizeof(dungeon_t));
    char **dungeon_map = malloc(sizeof(char *) * 22);
    int **tab_rooms = malloc(sizeof(int *) * 17);

    if (dungeon_map == NULL || dungeon == NULL || tab_rooms == NULL)
        return NULL;
    set_tab_rooms(tab_rooms);
    set_empty_map(dungeon_map);
    algo(dungeon_map);
}*/
