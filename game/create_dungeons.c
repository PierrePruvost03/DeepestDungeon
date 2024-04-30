/*
** EPITECH PROJECT, 2024
** create_dungeons
** File description:
** functions to create the whole dungeon
*/

#include "maps.h"

static void set_tab_rooms(int **tab_rooms)
{
    tab_rooms[16] = NULL;
    for (size_t i = 0; i < 16; i++) {
        tab_rooms[i] = malloc(sizeof(int) * 4);
    }
}

static void set_empty_map(char **dungeon_map)
{
    dungeon_map[21] = NULL;
    dungeon_map[0] = malloc(sizeof(char) * 22);
    dungeon_map[20] = malloc(sizeof(char) * 22);
    for (size_t i = 0; i < 21; i++) {
        dungeon_map[0][i] = 'x';
        dungeon_map[20][i] = 'x';
    }
    dungeon_map[0][21] = '\0';
    dungeon_map[20][21] = '\0';
    for (size_t i = 1; i < 20; i++) {
        dungeon_map[i] = malloc(sizeof(char) * 22);
        dungeon_map[i][0] = 'x';
        dungeon_map[i][20] = 'x';
        dungeon_map[i][21] = '\0';
        for (size_t j = 1; j < 20; j++) {
            dungeon_map[i][j] = ' ';
        }
    }
}

static void algo(char **dungeon_map)
{

}

dungeon_t *create_dungeon(void)
{
    dungeon_t *dungeon = malloc(sizeof(dungeon_t));
    char **dungeon_map = malloc(sizeof(char *) * 22);
    int **tab_rooms = malloc(sizeof(int *) * 17);

    if (dungeon_map == NULL || dungeon == NULL || tab_rooms == NULL)
        return NULL;
    set_tab_rooms(tab_rooms);
    set_empty_map(dungeon_map);
    algo(dungeon_map);
}
