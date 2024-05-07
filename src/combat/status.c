/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** status.c
*/

#include "combat.h"
#include <stdbool.h>

void change_sprite_action(entity_t *entity, int action)
{
    entity->rect.left = 0;
    sfTexture_destroy(entity->display[COMBAT_STATE]->texture);
    entity->display[COMBAT_STATE]->texture = sfTexture_createFromFile(
        COMBAT_ANIMATION[entity->id][action].path, NULL);
    sfSprite_setTexture(entity->display[COMBAT_STATE]->sprite,
        entity->display[COMBAT_STATE]->texture, sfTrue);
    sfSprite_setTextureRect(entity->display[COMBAT_STATE]->sprite,
            entity->rect);
    entity->status = action;
}

sfBool is_alive(entity_t *entity)
{
    if (entity->stats->HP + entity->mod->HP > 0)
        return sfTrue;
    return sfFalse;
}
