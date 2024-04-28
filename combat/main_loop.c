/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** main_loop.c
*/
#include "my.h"
#include "combat.h"

sfBool is_combat_start(dungeon_t *dungeon, entity_t *player)
{
    if (dungeon->maps[dungeon->id_actuall_map]->
        map[player->pos[1]][player->pos[0]] == MAP_MONSTER) {
        logs(INFO, "Combat starting...");
        return sfTrue;
    }
    return sfFalse;
}

static sfBool is_combat_finished(entity_t *player)
{
    if (player->stats->HP + player->mod->HP <= 0)
        return sfTrue;
    return sfFalse;
}

static void free_combat(sprite_t *backgrond, combat_t *combat)
{
    sfSprite_destroy(backgrond->sprite);
    sfTexture_destroy(backgrond->texture);
    free(backgrond);
    free(combat->field);
    free(combat);
}

static void reset_explo_sprites(entity_t *entity)
{
    sfSprite_setPosition(entity->display->sprite, (sfVector2f){
        MAP_VISIBLE_X / 2, MAP_VISIBLE_Y / 2
    });
    sfSprite_setTextureRect(entity->display->sprite, entity->rect);
    sfSprite_setScale(entity->display->sprite, (sfVector2f){0.38, 0.38});
}

void combat_loop(sfRenderWindow *window, entity_t *player)
{
    combat_t *info = set_combat(player);
    sprite_t *background = set_background(info);

    logs(INFO, "Combat loop start");
    while (sfRenderWindow_isOpen(window) &&
        is_combat_finished(player) != sfTrue) {
        combat_event_manager(window, player);
        sfRenderWindow_clear(window, sfBlack);
        draw_combat(window, info, background);
        sfRenderWindow_display(window);
    }
    logs(INFO, "Combat loop end");
    free_combat(background, info);
    reset_explo_sprites(player);
}
