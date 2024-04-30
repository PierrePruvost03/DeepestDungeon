/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** setup_combat.c
*/
#include "combat.h"
#include "my.h"

static void set_background_entity(combat_t *info, sfTexture *texture)
{
    sfImage *entity_palce = sfImage_createFromColor(50, 100, sfRed);

    for (int i = 0; i < NB_ENTITY_SQUAD; ++i) {
        sfTexture_updateFromImage(texture, entity_palce,
            50 + (i * 60) + 80, 150);
    }
    for (int i = 0; i < NB_ENTITY_SQUAD; ++i) {
        sfTexture_updateFromImage(texture, entity_palce,
            50 + (i * 60) + 360, 150);
    }
    free(entity_palce);
}

sprite_t *set_background(combat_t *info)
{
    sprite_t *background = NULL;

    logs(INFO, "Setting background map...");
    background = malloc(sizeof(sprite_t));
    background->sprite = sfSprite_create();
    background->texture = sfTexture_createFromFile(COMBAT_BG, NULL);
    set_background_entity(info, background->texture);
    sfSprite_setTexture(background->sprite, background->texture, sfTrue);
    sfSprite_setScale(background->sprite, (sfVector2f){3, 3});
    sfSprite_setPosition(background->sprite, (sfVector2f){-200, 0});
    logs(SUCCESS, "Bacground set OK");
    return background;
}

combat_t *set_combat(entity_t *player)
{
    combat_t *combat = malloc(sizeof(combat_t));

    logs(INFO, "Setting combat info...");
    combat->field = malloc(sizeof(entity_t) * NB_ENTITY_SQUAD * 2);
    for (int i = 0; i < NB_ENTITY_SQUAD; ++i) {
        if (player->squad[i] != NULL) {
            combat->field[i] = player->squad[i];
            combat->field[i]->animation = 0;
        } else
            combat->field[i] = NULL;
    }
    for (int i = 4; i < NB_ENTITY_SQUAD * 2; ++i) {
        combat->field[i] = NULL;
    }
    combat->clock = sfClock_create();
    combat->index_clock = 0;
    logs(SUCCESS, "Combat set OK");
    return combat;
}
