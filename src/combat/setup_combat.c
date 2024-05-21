/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** setup_combat.c
*/
#include "combat.h"
#include "my.h"

static void set_rect_to_combat(combat_t *info)
{
    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL)
            info->field[i]->rect = (sfIntRect){0, 0,
                COMBAT_ANIMATION[info->field[i]->id]->frame_x,
                COMBAT_ANIMATION[info->field[i]->id]->y_max};
    }
}

sprite_t *set_background()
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

static void set_field_player(combat_t *combat, entity_t *player)
{
    for (int i = 0; i < NB_ENTITY_SQUAD; ++i) {
        if (player->squad[i] != NULL) {
            combat->field[i] = player->squad[i];
            player->squad[i]->rect.left =
                arc4random() % COMBAT_ANIMATION[player->id]->nb_anim *
                COMBAT_ANIMATION[player->id]->y_max;
            sfSprite_setPosition(combat->field[i]->
                display[COMBAT_STATE]->sprite,
                (sfVector2f){(50 + (i * 60) + 80) * 3 - 320, 150 * 3 - 100});
        } else
            combat->field[i] = NULL;
    }
}

static void set_field_monster(combat_t *combat, entity_t *monster)
{
    int ind = NB_ENTITY_SQUAD;

    for (int i = 7; i > NB_ENTITY_SQUAD - 1; --i) {
        if (monster->squad[i - NB_ENTITY_SQUAD] != NULL) {
            sfSprite_setScale(monster->squad[i - NB_ENTITY_SQUAD]->
                display[COMBAT_STATE]->sprite, (sfVector2f){-3, 3});
            monster->squad[i - NB_ENTITY_SQUAD]->rect.left =
                arc4random() % COMBAT_ANIMATION[monster->id]->nb_anim *
                COMBAT_ANIMATION[monster->id]->y_max;
            combat->field[ind] = monster->squad[i - NB_ENTITY_SQUAD];
            sfSprite_setPosition(combat->field[ind]->
                display[COMBAT_STATE]->sprite,
                (sfVector2f){(50 + (ind * 60) + 80) * 3 + 180, 150 * 3 - 100});
        } else
            combat->field[ind] = NULL;
        ind += 1;
    }
}

static int *set_played_indicator(void)
{
    int *indicator = malloc(sizeof(int) * (NB_ENTITY_SQUAD * 2));

    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i)
        indicator[i] = WAIT;
    return indicator;
}

combat_t *set_combat(entity_t *player, entity_t *monster)
{
    combat_t *combat = malloc(sizeof(combat_t));

    logs(INFO, "Setting combat info...");
    combat->background = set_background();
    combat->field = malloc(sizeof(entity_t) * NB_ENTITY_SQUAD * 2);
    set_field_player(combat, player);
    set_field_monster(combat, monster);
    combat->clock = sfClock_create();
    combat->index_clock = 0;
    combat->turn = -1;
    combat->played = set_played_indicator();
    combat->capa_pressed = 0;
    set_rect_to_combat(combat);
    logs(SUCCESS, "Combat set OK");
    return combat;
}
