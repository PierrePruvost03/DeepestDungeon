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

static sprite_t *set_background(void)
{
    sprite_t *background = NULL;

    logs(INFO, "Setting background map...");
    background = malloc(sizeof(sprite_t));
    background->sprite = sfSprite_create();
    background->texture = sfTexture_createFromFile(COMBAT_BG, NULL);
    sfSprite_setTexture(background->sprite, background->texture, sfTrue);
    sfSprite_setScale(background->sprite, (sfVector2f){3, 3});
    sfSprite_setPosition(background->sprite, (sfVector2f){-200, 0});
    logs(SUCCESS, "Bacground set OK");
    return background;
}

static combat_t *set_combat(entity_t *player)
{
    combat_t *combat = malloc(sizeof(combat_t));

    logs(INFO, "Setting combat info...");
    combat->field = malloc(sizeof(entity_t) * NB_ENTITY_COMBAT);
    for (int i = 0; i < NB_ENTITY_COMBAT; ++i)
        combat->field[i] = NULL;
    logs(SUCCESS, "Combat set OK");
    return combat;
}

void combat_loop(sfRenderWindow *window, entity_t *player)
{
    sprite_t *background = set_background();
    combat_t *info = set_combat(player);

    logs(INFO, "Combat loop start");
    while (sfRenderWindow_isOpen(window) &&
        is_combat_finished(player) != sfTrue) {
        combat_event_manager(window, player);
        sfRenderWindow_clear(window, sfBlack);
        sfRenderWindow_drawSprite(window, background->sprite, NULL);
        sfRenderWindow_display(window);
    }
    logs(INFO, "Combat loop end");
    free_combat(background, info);
}
