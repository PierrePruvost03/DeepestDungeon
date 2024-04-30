/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** set_display_entity.c
*/
#include "entity.h"
#include "maps.h"
#include "combat.h"

void set_entity_sprite_explo(entity_t *entity, int entity_enum)
{
    entity->display[EXPLO_STATE] = malloc(sizeof(sprite_t));
    entity->display[EXPLO_STATE]->sprite = sfSprite_create();
    entity->display[EXPLO_STATE]->texture = sfTexture_createFromFile(
        ENTITY_EXPLO_SPRITE_FILEPATH[entity_enum], NULL
    );
    entity->rect = (sfIntRect){45, 55, 220, 220};
    sfSprite_setTexture(entity->display[EXPLO_STATE]->sprite,
        entity->display[EXPLO_STATE]->texture, sfTrue);
    sfSprite_setPosition(entity->display[EXPLO_STATE]->sprite, (sfVector2f){
        MAP_VISIBLE_X / 2, MAP_VISIBLE_Y / 2
    });
    sfSprite_setTextureRect(entity->display[EXPLO_STATE]->sprite,
        entity->rect);
    sfSprite_setScale(entity->display[EXPLO_STATE]->sprite,
        (sfVector2f){0.38, 0.38});
}

void set_entity_sprite_combat(entity_t *entity, int entity_enum)
{
    entity->display[COMBAT_STATE] = malloc(sizeof(sprite_t));
    entity->display[COMBAT_STATE]->sprite = sfSprite_create();
    entity->display[COMBAT_STATE]->texture = sfTexture_createFromFile(
        COMBAT_ANIMATION[entity_enum]->path, NULL
    );
    entity->rect = (sfIntRect){0, 0,
        COMBAT_ANIMATION[entity_enum]->frame_x,
        COMBAT_ANIMATION[entity_enum]->y_max};
    sfSprite_setTexture(entity->display[COMBAT_STATE]->sprite,
        entity->display[COMBAT_STATE]->texture, sfTrue);
    sfSprite_setTextureRect(entity->display[COMBAT_STATE]->sprite,
        entity->rect);
    sfSprite_setScale(entity->display[COMBAT_STATE]->sprite,
        (sfVector2f){3, 3});
}
