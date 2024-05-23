/*
** EPITECH PROJECT, 2024
** pnj
** File description:
** functions to manage_pnj
*/

#include <stdio.h>
#include <stdbool.h>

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
            pnjs[i]->co_room.y == map->co_map.y 
            && pnjs[i]->pos[0] == x && pnjs[i]->pos[1] == y)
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

static pnj_t *find_pnj(dungeon_t *dungeon)
{
    maps_t map = ACTUAL_MAP;

    for (size_t i = 0; i < NB_PNJ; i++) {
        if (dungeon->pnjs[i]->co_room.x == map.co_map.x &&
            dungeon->pnjs[i]->co_room.y == map.co_map.y)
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

static void dialogue_if_squad_full(pnj_t *pnj, display_t *display,
    entity_t *player, sfEvent e)
{
    if (my_strcmp(pnj->text->dialogue, DIALOGUE_SQUAD_FULL) != 0) {
        pnj->text->dialogue = DIALOGUE_SQUAD_FULL;
        sfText_setString(pnj->text->text, pnj->text->dialogue);
    }
    if (e.type == sfEvtClosed)
        sfRenderWindow_close(display->window);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeySpace))
        pnj->is_talking = false;
}

static void dialogue_if_squad_not_full(pnj_t *pnj, display_t *display,
    entity_t *player, sfEvent e)
{
    if (e.type == sfEvtClosed)
        sfRenderWindow_close(display->window);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeySpace))
        set_next_dialogue(pnj);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeyY) &&
        pnj->dialogue[pnj->dialogue_line + 1] == NULL) {
        add_pnj_to_squad(player, pnj);
        combat_loop(display, player, NO_BOSS);
        pnj->is_talking = false;
    }
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeyN) &&
        pnj->dialogue[pnj->dialogue_line + 1] == NULL) {
        pnj->is_talking = false;
        pnj->dialogue_line = 0;
        pnj->text->dialogue = pnj->dialogue[pnj->dialogue_line];
    }
    pnj->text->dialogue = pnj->dialogue[pnj->dialogue_line];
    sfText_setString(pnj->text->text, pnj->text->dialogue);
}

static void manage_dialogue(pnj_t *pnj, display_t *display, entity_t *player)
{
    sfEvent e;

    while (sfRenderWindow_pollEvent(display->window, &e)) {
        if (squad_size(player) == 4)
            dialogue_if_squad_full(pnj, display, player, e);
        else
            dialogue_if_squad_not_full(pnj, display, player, e);
    }
}

void display_dialogue(dungeon_t *dungeon, entity_t *player,
    display_t *display, pnj_t *pnj)
{
    sfRenderWindow_drawSprite(display->window, dungeon->display->sprite, NULL);
    display_player(display->window, player);
    sfRenderWindow_drawSprite(display->window, pnj->text->sprite->sprite, NULL);
    sfRenderWindow_drawText(display->window, pnj->text->text, NULL);
    sfRenderWindow_display(display->window);
    sfRenderWindow_clear(display->window, sfBlack);
}

static void dialogue(dungeon_t *d, entity_t *p, display_t *display)
{
    sfEvent e;
    pnj_t *pnj = find_pnj(d);

    while (sfRenderWindow_isOpen(display->window) && pnj->is_talking == true &&
        pnj->status_quest != DONE) {
        manage_dialogue(pnj, display, p);
        display_dialogue(d, p, display, pnj);
    }
}

void manage_pnj(dungeon_t *d, entity_t *p, display_t *display)
{
    pnj_t *pnj = find_pnj(d);

    if (pnj == NULL)
        return;
    if (sfKeyboard_isKeyPressed(sfKeyE)) {
        if (is_close_to_pnj(pnj, p) == true) {
            pnj->is_talking = true;
            dialogue(d, p, display);
        }
    }
}