/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** display_combat.c
*/
#include "combat.h"
#include "my.h"

void draw_turn_entity(sfRenderWindow *window, combat_t *info)
{
    sfVector2f pos = sfSprite_getPosition(info->field[info->turn]->
        display[COMBAT_STATE]->sprite);
    sfRectangleShape *rect = sfRectangleShape_create();

    if (info->turn < NB_ENTITY_SQUAD) {
        sfRectangleShape_setSize(rect, (sfVector2f){80, 5});
        sfRectangleShape_setFillColor(rect, sfRed);
        sfRectangleShape_setPosition(rect,
            (sfVector2f){pos.x + 140, pos.y + 400});
        sfRenderWindow_drawRectangleShape(window, rect, NULL);
    } else {
        sfRectangleShape_setSize(rect, (sfVector2f){80, 5});
        sfRectangleShape_setFillColor(rect, sfRed);
        sfRectangleShape_setPosition(rect,
            (sfVector2f){pos.x - 220, pos.y + 400});
        sfRenderWindow_drawRectangleShape(window, rect, NULL);
    }
    sfRectangleShape_destroy(rect);
}

void display_damage_hit(sfRenderWindow *window, combat_t *info,
    int nb_hit, sfBool crit)
{
    sfVector2f pos;
    sfText *hit = NULL;
    sfFont *font = sfFont_createFromFile("assets/font/font.otf");

    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL && info->field[i]->status == HURT) {
            pos = sfSprite_getPosition(info->field[i]->
                display[COMBAT_STATE]->sprite);
            hit = sfText_create();
            if (i < NB_ENTITY_SQUAD)
                sfText_setPosition(hit,
                    (sfVector2f){pos.x + 100, pos.y + 130});
            else
                sfText_setPosition(hit,
                    (sfVector2f){pos.x - 150, pos.y + 130});
            sfText_setColor(hit, sfRed);
            sfText_setFont(hit, font);
            sfText_setString(hit, "5");
            sfText_setCharacterSize(hit, 40);
            sfRenderWindow_drawText(window, hit, NULL);
            sfText_destroy(hit);
        }
    }
    sfFont_destroy(font);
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

void draw_combat(sfRenderWindow *window, combat_t *info)
{
    sfRenderWindow_drawSprite(window, info->background->sprite, NULL);
    draw_filed_entity(window, info);
    draw_turn_entity(window, info);
}
