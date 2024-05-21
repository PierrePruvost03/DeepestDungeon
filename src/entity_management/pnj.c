/*
** EPITECH PROJECT, 2024
** pnj
** File description:
** functions to manage_pnj
*/

#include "entity.h"
#include "game.h"

#include "stdbool.h"

static pnj_t *find_pnj(dungeon_t *dungeon)
{
    maps_t *map = get_actual_map(dungeon);

    for (size_t i = 0; i < NB_PNJ; i++) {
        if (dungeon->pnjs[i]->id_room == map->id)
            return dungeon->pnjs[i];
    }
    return NULL;
}

static bool is_close_to_pnj(pnj_t *pnj, entity_t *play)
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
    if (pnj->dialogue[pnj->dialogue_line + 1] == NULL)
        return;
    else {
        pnj->dialogue_line++;
        pnj->text->dialogue = pnj->dialogue[pnj->dialogue_line];
        sfText_setString(pnj->text->text, pnj->text->dialogue);
    }
}

static void manage_dialogue(pnj_t *pnj, sfEvent e, sfRenderWindow *w)
{
    if (e.type == sfEvtClosed)
        sfRenderWindow_close(w);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeySpace))
        set_next_dialogue(pnj);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeyY) &&
        pnj->dialogue[pnj->dialogue_line + 1] == NULL)
        //start_combat
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeyN) &&
        pnj->dialogue[pnj->dialogue_line + 1] == NULL)
        pnj->is_talking = false;
}

static void dialogue(dungeon_t *d, entity_t *p, sfRenderWindow *w, sprite_t *s)
{
    sfEvent e;
    pnj_t *pnj = find_pnj(d);

    printf("a\n");
    while (sfRenderWindow_isOpen(w) && pnj->is_talking == true) {
        while (sfRenderWindow_pollEvent(w, &e)) {
            manage_dialogue(pnj, e, w);
        }
        display(d, p, w, s);
    }
}

void manage_pnj(dungeon_t *d, entity_t *p, sfRenderWindow *w, sprite_t *s)
{
    pnj_t *pnj = find_pnj(d);

    printf("deb\n");
    if (pnj == NULL)
        return;
    printf("aft\n");
    if (sfKeyboard_isKeyPressed(sfKeyE)) {
        if (is_close_to_pnj(pnj, p)) {
            pnj->is_talking = true;
            dialogue(d, p, w, s);
        }
    }
}