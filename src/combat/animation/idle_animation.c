/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** idle_animation.c
*/

#include "combat.h"

static sfBool dead_animation_over(entity_t *entity)
{
    if (entity != NULL && is_alive(entity) == sfFalse &&
        entity->rect.left + COMBAT_ANIMATION[entity->id][entity->status]
        .frame_x + 1 > COMBAT_ANIMATION[entity->id][entity->status].x_max)
        return sfTrue;
    return sfFalse;
}

static void short_animation_loop(entity_t *entity)
{
    if (entity->status == IDLE)
        return;
    if (entity != NULL &&
        entity->rect.left + COMBAT_ANIMATION[entity->id][entity->status]
        .frame_x + 1 > COMBAT_ANIMATION[entity->id][entity->status].x_max) {
        change_sprite_action(entity, IDLE);
    }
}

static void move_rect_sprite_combat(entity_t *entity)
{
    if (entity == NULL || dead_animation_over(entity) == sfTrue)
        return;
    short_animation_loop(entity);
    if (entity->rect.left + COMBAT_ANIMATION[entity->id][entity->status]
        .frame_x + 1 > COMBAT_ANIMATION[entity->id][entity->status].x_max) {
        entity->rect.left = 0;
        sfSprite_setTextureRect(entity->display[COMBAT_STATE]->sprite,
            entity->rect);
    } else {
        entity->rect.left += COMBAT_ANIMATION[entity->id][entity->status]
            .frame_x;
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
    if (seconds > (ANIMATION_SPEED * info->index_clock)) {
        for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
            move_rect_sprite_combat(info->field[i]);
        }
    info->index_clock += 1;
    }
}
