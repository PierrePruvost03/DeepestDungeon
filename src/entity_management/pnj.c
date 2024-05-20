/*
** EPITECH PROJECT, 2024
** pnj
** File description:
** functions to manage_pnj
*/

#include "entity.h"
#include "game.h"

#include "stdbool.h"

pnj_t *find_pnj(dungeon_t *dungeon)
{
    maps_t *map = get_actual_map(dungeon);

    for (size_t i = 0; i < NB_PNJ; i++) {
        if (dungeon->pnjs[i]->id_room == map->id)
            return dungeon->pnjs[i];
    }
    return NULL;
}

bool is_close_to_pnj(pnj_t *pnj, entity_t *play)
{
    if (pnj->pos[0] == play->pos[0] && (pnj->pos[1] + 1 == play->pos[1] ||
        pnj->pos[1] - 1 == play->pos[1]))
        return true;
    if (pnj->pos[0] + 1 == play->pos[0] && (pnj->pos[1] + 1 == play->pos[1] ||
        pnj->pos[1] - 1 == play->pos[1] || pnj->pos[1] == play->pos[1]))
        return true;
    if (pnj->pos[0] - 1 == play->pos[0] && (pnj->pos[1] + 1 == play->pos[1] ||
        pnj->pos[1] - 1 == play->pos[1] || pnj->pos[1] == play->pos[1]))
        return true;
    return false;
}

static void set_next_dialogue(pnj_t *pnj)
{
    return;
}

void dialogue_loop(dungeon_t *d, entity_t *p, sfRenderWindow *w, sprite_t *s)
{
    sfEvent e;

    while (sfRenderWindow_isOpen(w)) {
        if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeySpace))
            set_next_dialogue(d->pnjs);

    }
}

void manage_pnj(dungeon_t *d, entity_t *p, sfRenderWindow *w, sprite_t *s)
{
    pnj_t *pnj = find_pnj(d);

    if (pnj == NULL)
        return;
    if (sfKeyboard_isKeyPressed(sfKeyE)) {
        if (is_close_to_pnj(pnj, p)) {
            pnj->is_talking = true;
            dialogue(d, p, w, s);
        }
    }
}