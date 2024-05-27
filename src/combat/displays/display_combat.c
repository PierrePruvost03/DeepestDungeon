/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** display_combat.c
*/
#include "combat.h"
#include "capacity.h"
#include "my.h"

void draw_turn_entity(display_t *display, combat_t *info)
{
    sfVector2f pos = sfSprite_getPosition(info->field[info->turn]->
        display[COMBAT_STATE]->sprite);

    if (info->turn < NB_ENTITY_SQUAD) {
        sfSprite_setPosition(display->tab[TURN_CHOOSE].sprite, (sfVector2f)
            {pos.x + 130 - (128 - COMBAT_ANIMATION[info->field[info->turn]
            ->id][IDLE].frame_x), pos.y + 140 - (128 - COMBAT_ANIMATION
            [info->field[info->turn]->id][IDLE].frame_x) * 3});
        sfRenderWindow_drawSprite(display->window,
            display->tab[TURN_CHOOSE].sprite, NULL);
    } else {
        sfSprite_setPosition(display->tab[TURN_CHOOSE].sprite, (sfVector2f)
            {pos.x - 230 + (128 - COMBAT_ANIMATION[info->field[info->turn]
            ->id][IDLE].frame_x), pos.y + 140 - (128 - COMBAT_ANIMATION
            [info->field[info->turn]->id][IDLE].frame_x) * 3});
        sfRenderWindow_drawSprite(display->window,
            display->tab[TURN_CHOOSE].sprite, NULL);
    }
}

static void display_focus_pos(display_t *display, int i)
{
    if (i < NB_ENTITY_SQUAD) {
        sfSprite_setPosition(display->tab[SELECT_BUFF].sprite,
            (sfVector2f){(i * 180) + 190, 750});
        sfRenderWindow_drawSprite(display->window,
            display->tab[SELECT_BUFF].sprite, NULL);
    } else {
        sfSprite_setPosition(display->tab[SELECT_DMG].sprite,
            (sfVector2f){(i * 180) + 340, 750});
        sfRenderWindow_drawSprite(display->window,
            display->tab[SELECT_DMG].sprite, NULL);
    }
}

static void draw_focus(display_t *display, combat_t *info)
{
    if (info->capa_pressed == 0)
        return;
    if (CAPACITY[info->field[info->turn]->capacities
        [info->capa_pressed - 3]].type == SELF) {
        display_focus_pos(display, info->turn);
        return;
    }
    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL && CAPACITY[info->field[info->turn]->
            capacities[info->capa_pressed - 3]].focus[i] == 1 &&
            info->field[i]->status != DEAD) {
            display_focus_pos(display, i);
        }
    }
}

void draw_filed_entity(sfRenderWindow *window, combat_t *info)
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
    sfRenderWindow_clear(display->window, sfBlack);
    sfRenderWindow_drawSprite(display->window,
        info->background->sprite, NULL);
    if (info->turn < NB_ENTITY_SQUAD) {
        display_stats_combat(display, info);
        display_capacities_combat(display, info);
    }
    display_health_bar(display->window, display->tab, info);
    display_lvl_combat(display, info);
    draw_filed_entity(display->window, info);
    draw_turn_entity(display, info);
    draw_focus(display, info);
    sfRenderWindow_display(display->window);
}
