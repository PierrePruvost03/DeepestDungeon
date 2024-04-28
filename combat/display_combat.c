/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** display_combat.c
*/
#include "combat.h"
#include "my.h"

static void draw_filed_entity(sfRenderWindow *window, combat_t *info)
{
    for (int i = 0; i < NB_ENTITY_SQUAD; ++i)
        if (info->field[i] != NULL) {
            sfSprite_setScale(info->field[i]->display->sprite,
                (sfVector2f){1, 1});
            sfSprite_setPosition(info->field[i]->display->sprite,
                (sfVector2f){(50 + (i * 60) + 80) * 3 - 200, 150 * 3 + 170});
            sfRenderWindow_drawSprite(window, info->field[i]->display->sprite,
                NULL);
        }
    for (int i = 4; i < NB_ENTITY_SQUAD * 2; ++i)
        if (info->field[i] != NULL) {
            sfSprite_setPosition(info->field[i]->display->sprite,
                (sfVector2f){(50 + (i * 60) + 360) * 3 - 200, 150 * 3 + 170});
            sfRenderWindow_drawSprite(window, info->field[i]->display->sprite,
                NULL);
        }
}

void draw_combat(sfRenderWindow *window, combat_t *info, sprite_t *background)
{
    sfRenderWindow_drawSprite(window, background->sprite, NULL);
    draw_filed_entity(window, info);
}
