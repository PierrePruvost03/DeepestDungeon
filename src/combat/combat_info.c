/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** status.c
*/

#include "combat.h"
#include "my.h"
#include <stdbool.h>

sfBool is_combat_finished(combat_t *info, entity_t *player, display_t *display)
{
    if (player->status == DEAD) {
        display_xp_gain(info, display);
        return sfTrue;
    }
    for (int i = NB_ENTITY_SQUAD; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL && info->field[i]->status != DEAD)
            return sfFalse;
    }
    display_xp_gain(info, display);
    return sfTrue;
}

sfBool is_combat_start(dungeon_t *dungeon, entity_t *player)
{
    if (ACTUAL_MAP.char_map[player->pos[1]][player->pos[0]] == MAP_MONSTER) {
        logs(INFO, "Combat starting...");
        return sfTrue;
    }
    return sfFalse;
}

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
