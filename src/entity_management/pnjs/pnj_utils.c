/*
** EPITECH PROJECT, 2024
** pnj_utils
** File description:
** functions to manage/use pnjs
*/

#include "entity.h"
#include "game.h"
#include "combat.h"
#include "my.h"

pnj_t *find_p_not_used(pnj_t **pnjs)
{
    int id = 0;

    for (size_t i = 0; i < NB_PNJ; i++) {
        if (pnjs[i]->pos[0] == -1 && pnjs[i]->pos[1] == -1)
            return pnjs[i];
    }
    return NULL;
}

static void set_new_pnj(pnj_t **pnjs, sfVector2i room, int x, int y)
{
    pnj_t *pnj = find_p_not_used(pnjs);

    if (pnj == NULL)
        return;
    pnj->co_room = room;
    pnj->pos[0] = x;
    pnj->pos[1] = y;
}

void set_pnj(pnj_t **pnjs, maps_t *map, int x, int y)
{
    if (map->char_map[y][x] != MAP_PNJ)
        return;
    for (size_t i = 0; i < NB_PNJ; i++) {
        if (pnjs[i]->co_room.x == map->co_map.x &&
            pnjs[i]->co_room.y == map->co_map.y &&
            pnjs[i]->pos[0] == x && pnjs[i]->pos[1] == y)
            return;
    }
    set_new_pnj(pnjs, map->co_map, x, y);
}

void set_pnj_in_map(maps_t *map, pnj_t **pnjs)
{
    for (size_t y = 1; y < 20; y++) {
        for (size_t x = 1; x < 20; x++) {
            set_pnj(pnjs, map, x, y);
        }
    }
}
