/*
** EPITECH PROJECT, 2024
** pnj
** File description:
** functions to manage_pnj
*/

#include "entity.h"
#include "game.h"
#include "combat.h"

#include <stdbool.h>

void find_p_in_map(maps_t *map, pnj_t *pnj)
{
    for (size_t i = 1; i < 20; i++) {
        for (size_t j = 1; j < 20; j++) {
            if (map->map[i][j] == MAP_PNJ) {
                pnj->id_room = map->id;
                pnj->pos[0] = j;
                pnj->pos[1] = i;
            }
        }
    }
}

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
    printf("dialogue: %s\n", pnj->dialogue[pnj->dialogue_line]);
}

static void manage_dialogue(pnj_t *pnj, sfEvent e, display_t *display, entity_t *p)
{
    if (e.type == sfEvtClosed)
        sfRenderWindow_close(display->window);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeySpace))
        set_next_dialogue(pnj);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeyY) &&
        pnj->dialogue[pnj->dialogue_line + 1] == NULL)
        combat_loop(display, p);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeyN) &&
        pnj->dialogue[pnj->dialogue_line + 1] == NULL) {
        pnj->is_talking = false;
        pnj->dialogue_line = 0;
        pnj->text->dialogue = pnj->dialogue[pnj->dialogue_line];
    }
    pnj->text->dialogue = pnj->dialogue[pnj->dialogue_line];
    sfText_setString(pnj->text->text, pnj->text->dialogue);
}

static void display_player(sfRenderWindow *window, entity_t *player)
{
    sfTime time;

    time = sfClock_getElapsedTime(player->clock);
    if (time.microseconds > 500000) {
        if (player->rect.left + 32 > 96)
            player->rect.left = 0;
        else
            player->rect.left += 32;
        sfSprite_setTextureRect(player->display[EXPLO_STATE]->sprite,
            player->rect);
        sfClock_restart(player->clock);
    }
    sfRenderWindow_drawSprite(window, player->display[EXPLO_STATE]->sprite, NULL);
}

void display_p(dungeon_t *d, entity_t *p, display_t *display)
{
    sfRenderWindow_drawSprite(display->window, display->tab[TEST_BACKGROUND].sprite, NULL);
    sfRenderWindow_drawSprite(display->window, d->display->sprite, NULL);
    display_player(display->window, p);
}

static void dialogue(dungeon_t *d, entity_t *p, display_t *display)
{
    sfEvent e;
    pnj_t *pnj = find_pnj(d);

<<<<<<< HEAD
    while (sfRenderWindow_isOpen(display->window) && pnj->is_talking == true) {
        while (sfRenderWindow_pollEvent(display->window, &e)) {
            manage_dialogue(pnj, e, display->window, p);
        }
        display_p(d, p, display);
        sfRenderWindow_drawSprite(display->window, pnj->text->sprite->sprite, NULL);
        sfRenderWindow_drawText(display->window, pnj->text->text, NULL);
        sfRenderWindow_display(display->window);
        sfRenderWindow_clear(display->window, sfBlack);
=======
    while (sfRenderWindow_isOpen(w) && pnj->is_talking == true &&
        pnj->status_quest != DONE) {
        manage_dialogue(pnj, w, p);
        display_p(d, p, w, s);
        sfRenderWindow_drawSprite(w, pnj->text->sprite->sprite, NULL);
        sfRenderWindow_drawText(w, pnj->text->text, NULL);
        sfRenderWindow_display(w);
        sfRenderWindow_clear(w, sfBlack);
>>>>>>> refs/remotes/origin/main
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