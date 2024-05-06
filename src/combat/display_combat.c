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
            sfRenderWindow_drawSprite(window, info->field[i]->
                display[COMBAT_STATE]->sprite, NULL);
        }
    for (int i = 4; i < NB_ENTITY_SQUAD * 2; ++i)
        if (info->field[i] != NULL) {
            sfRenderWindow_drawSprite(window, info->field[i]->
                display[COMBAT_STATE]->sprite, NULL);
        }
}

static void draw_character_turn(sfRenderWindow *window, entity_t *entity)
{
    for (int i = 0; i < 4; ++i) {
        if (entity->spells[i] != NULL) {
            sfRenderWindow_drawRectangleShape(window, entity->spells[i], NULL);
        }
    }
}

void draw_combat(sfRenderWindow *window, combat_t *info, sprite_t *background)
{
    sfRenderWindow_drawSprite(window, background->sprite, NULL);
    draw_character_turn(window, info->field[info->turn]);
    draw_filed_entity(window, info);
}
