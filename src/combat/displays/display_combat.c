/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** display_combat.c
*/
#include "combat.h"
#include "capacity.h"
#include "my.h"
#include <string.h>

void draw_turn_entity(display_t *display, combat_t *info)
{
    sfVector2f pos = sfSprite_getPosition(info->field[info->turn]->
        display[COMBAT_STATE]->sprite);

    if (info->turn < NB_ENTITY_SQUAD) {
        sfSprite_setPosition(display->tab[TURN_CHOOSE].sprite,
            (sfVector2f){pos.x + 140, pos.y + 400});
        sfRenderWindow_drawSprite(display->window,
            display->tab[TURN_CHOOSE].sprite, NULL);
    } else {
        sfSprite_setPosition(display->tab[TURN_CHOOSE].sprite,
            (sfVector2f){pos.x - 220, pos.y + 400});
        sfRenderWindow_drawSprite(display->window,
            display->tab[TURN_CHOOSE].sprite, NULL);
    }
}

void display_damage_hit(display_t *display, combat_t *info,
    cap_info_t *cap)
{
    sfVector2f pos;
    sfText *hit = NULL;
    sfFont *font = sfFont_createFromFile(FONT);
    char hit_nb[100];
    char *result = NULL;

    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL && cap->entity_hit[i] != IGNORE) {
            sprintf(hit_nb, "%d", cap->entity_hit[i]);
            pos = sfSprite_getPosition(info->field[i]->
                display[COMBAT_STATE]->sprite);
            hit = sfText_create();
            if (i < NB_ENTITY_SQUAD)
                sfText_setPosition(hit,
                    (sfVector2f){pos.x + 100, pos.y + 130});
            else
                sfText_setPosition(hit,
                    (sfVector2f){pos.x - 150, pos.y + 130});
            if (cap->type[i] == HEAL || cap->type[i] == HEAL_CRIT)
                sfText_setColor(hit, sfGreen);
            else if (cap->type[i] == STAT_DOWN)
                sfText_setColor(hit, sfMagenta);
            else if (cap->type[i] == STAT_UP)
                sfText_setColor(hit, sfYellow);
            else
                sfText_setColor(hit, sfRed);
            sfText_setFont(hit, font);
            if (cap->type[i] == MISS) {
                sfText_setString(hit, "MISS");
                sfText_setColor(hit, sfBlue);
            } else {
                if (cap->type[i] == HEAL_CRIT || cap->type[i] == CRIT)
                    result = strcat(hit_nb, "\nCRIT");
                else
                    result = strcat(hit_nb, " ");
                sfText_setString(hit, result);
            }
            sfText_setCharacterSize(hit, 30);
            sfRenderWindow_drawText(display->window, hit, NULL);
            sfText_destroy(hit);
        }
    }
    sfFont_destroy(font);
}

static void draw_focus(display_t *display, combat_t *info)
{
    if (info->capa_pressed == 0)
        return;
    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (CAPACITY[info->field[info->turn]->
            capacities[info->capa_pressed - 3]].range[i] == 1) {
        }
    }
}

static void draw_filed_entity(sfRenderWindow *window, combat_t *info)
{
    for (int i = 0; i < NB_ENTITY_SQUAD; ++i)
        if (info->field[i] != NULL) {
            sfRenderWindow_drawSprite(window, info->field[i]->
                display[COMBAT_STATE]->sprite, NULL);
        }
    for (int i = 4; i < NB_ENTITY_SQUAD * 2; ++i)
        if (info->field[i] != NULL) {
            sfRenderWindow_drawSprite(window, info->field[i]->
                display[COMBAT_STATE]->sprite, NULL);
        }
}

void draw_combat(display_t *display, combat_t *info)
{
    sfRenderWindow_drawSprite(display->window,
        info->background->sprite, NULL);
    draw_filed_entity(display->window, info);
    draw_turn_entity(display, info);
}
