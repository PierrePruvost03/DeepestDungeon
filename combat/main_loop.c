/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** main_loop.c
*/
#include "combat.h"

sfBool is_combat_start(dungeon_t *dungeon, entity_t *player)
{
    if (dungeon->maps[dungeon->id_actuall_map]->map[player->pos[1]][player->pos[0]] == MAP_MONSTER)
        return sfTrue;
    return sfFalse;
}

static sfBool is_combat_finished(entity_t *player)
{
    if (player->stats->HP + player->mod->HP <= 0)
        return sfTrue;
    return sfFalse;
}

static sprite_t *set_background(void)
{
    sprite_t *background = malloc(sizeof(sprite_t));

    background->sprite = sfSprite_create();
    background->texture = sfTexture_createFromFile(COMBAT_BG, NULL);
    sfSprite_setTexture(background->sprite, background->texture, sfTrue);
    sfSprite_setScale(background->sprite, (sfVector2f){3, 3});
    sfSprite_setPosition(background->sprite, (sfVector2f){-200, 0});
    return background;
}

void combat_loop(sfRenderWindow *window, entity_t *player)
{
    sprite_t *background = set_background();

    while (sfRenderWindow_isOpen(window) &&
        is_combat_finished(player) != sfTrue) {
        combat_event_manager(window, player);
        sfRenderWindow_clear(window, sfBlack);
        sfRenderWindow_drawSprite(window, background->sprite, NULL);
        sfRenderWindow_display(window);
    }
}
