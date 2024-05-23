/*
** EPITECH PROJECT, 2024
** manage_dialogue
** File description:
** functions to mnage dialogue with pnj
*/

#include "game.h"
#include "maps.h"
#include "entity.h"
#include "combat.h"
#include "tuto.h"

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

static void dialogue_before(pnj_t *pnj, display_t *display,
    entity_t *player, sfEvent e)
{
    if (e.type == sfEvtClosed)
        sfRenderWindow_close(display->window);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeySpace) && 
        (pnj->dialogue_line < ID_DIALOGUE_TUTO_START))
        set_next_dialogue(pnj);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeyY) &&
        pnj->dialogue_line == ID_DIALOGUE_TUTO_START) {
        add_pnj_to_squad(player, pnj);
        combat_loop(display, player, NO_BOSS);
        pnj->status_quest = DONE;
    }
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeyN) &&
        pnj->dialogue_line == ID_DIALOGUE_TUTO_START) {
        pnj->dialogue_line = ID_DIALOGUE_NO_TUTO;
        pnj->status_quest = DONE;
    }
    pnj->text->dialogue = pnj->dialogue[pnj->dialogue_line];
    sfText_setString(pnj->text->text, pnj->text->dialogue);
}

static void dialogue_after(pnj_t *pnj, display_t *display,
    entity_t *player, sfEvent e)
{
    if (e.type == sfEvtClosed)
        sfRenderWindow_close(display->window);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeySpace) && 
        (pnj->dialogue_line < ID_DIALOGUE_NO_TUTO))
        set_next_dialogue(pnj);
    if (e.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeySpace) && 
        (pnj->dialogue_line + 1 >= ID_DIALOGUE_NO_TUTO))
        pnj->is_talking = false;
    pnj->text->dialogue = pnj->dialogue[pnj->dialogue_line];
    sfText_setString(pnj->text->text, pnj->text->dialogue);
}

void dialogue_tuto(dungeon_t *d ,pnj_t *pnj, display_t *display, entity_t *player)
{
    sfEvent e;

    while (sfRenderWindow_isOpen(display->window) && pnj->is_talking == true) {
        while (sfRenderWindow_pollEvent(display->window, &e)) {
            if (pnj->status_quest == NOT_DONE)
                dialogue_before(pnj, display, player, e);
            else
                dialogue_after(pnj, display, player, e);
        }
        display_dialogue(d, player, display, pnj);
    }
}

void manage_pnj_tuto(dungeon_t *d, entity_t *p, display_t *display, pnj_t *pnj)
{
    if (sfKeyboard_isKeyPressed(sfKeyE)) {
        if (is_close_to_pnj(pnj, p) == true) {
            pnj->is_talking = true;
            dialogue_tuto(d, pnj, display, p);
        }
    }
}