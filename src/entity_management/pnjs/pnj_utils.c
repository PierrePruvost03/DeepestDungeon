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

static bool is_all_pnj_used(pnj_t **pnjs)
{
    int nb_used = 0;

    for (size_t i = 0; i < NB_PNJ; i++) {
        if (pnjs[i]->pos[0] == -1)
            nb_used++;
    }
    if (nb_used == NB_PNJ)
        return true;
    else
        return false;
}

pnj_t *find_p_not_used(pnj_t **pnjs)
{
    int id = 0;

    if (is_all_pnj_used(pnjs) == false)
        return NULL;
    while (1) {
        id = arc4random() % (NB_PNJ - 1);
        if (pnjs[id]->pos[0] == -1)
            return pnjs[id];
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
