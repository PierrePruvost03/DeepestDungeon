/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** get_new_map.c
*/

#include "game.h"
#include "my.h"

static int is_entity(char **map, int x, int y)
{
    if (map[x][y] == MAP_PNJ || map[x][y] == MAP_MONSTER ||
        map[x][y] == MAP_BOSS)
        return 1;
    return 0;
}

static int get_nb_entity_in_map(char **map)
{
    int nb_entity = 0;

    for (int x = 0; x < SIZE_MAP; ++x) {
        for (int y = 0; y < SIZE_MAP; ++y) {
            nb_entity += is_entity(map, x, y);            
        }
    }
    return nb_entity;
}

void get_sprite_map(dungeon_t *dungeon, entity_t *player)
{
    char **map = ACTUAL_MAP.char_map;
    int i = 0;

    logs(INFO, "Setting new dungeon map...");
    dungeon->nb_entity = get_nb_entity_in_map(map);
    dungeon->display = malloc(sizeof(sprite_t) *
        ((SIZE_MAP * SIZE_MAP) + dungeon->nb_entity));
    for (int y = 0; map[y] != NULL; ++y) {
        for (int x = 0; map[y][x] != '\0'; ++x) {
            i = draw_square(dungeon, i, x, y);
        }
    }
    logs(SUCCESS, "Map set OK");
    move_sprites_map(dungeon, (MAP_VISIBLE_X / 2) / MAP_SQUARE
        - player->pos[0], (MAP_VISIBLE_Y / 2) / MAP_SQUARE - player->pos[1]);
}
