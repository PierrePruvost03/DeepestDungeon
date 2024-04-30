/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** idle_animation.c
*/

#include "combat.h"

static void move_rect_sprite(entity_t *entity)
{
    if (entity->rect.left + 129 > COMBAT_ANIMATION[entity->id]->x_max) {
        entity->rect.left = 0;
        sfSprite_setTextureRect(entity->display[COMBAT_STATE]->sprite,
            entity->rect);
    }
    else {
        entity->rect.left += 128;
        sfSprite_setTextureRect(entity->display[COMBAT_STATE]->sprite,
            entity->rect);
    }
}

void anim_idle_field(combat_t *info)
{
    sfTime time;
    float seconds;

    time = sfClock_getElapsedTime(info->clock);
    seconds = time.microseconds / 1000000.0;
    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL && seconds >
            (ANIMATION_SPEED * info->index_clock)) {
            move_rect_sprite(info->field[i]);
            info->index_clock += 1;
        }
    }
}
