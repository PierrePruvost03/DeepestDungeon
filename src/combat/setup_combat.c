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

sprite_t *set_background(void)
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

static void set_item_stats_combat(entity_t *entity)
{
    if (entity->item != -1) {
        entity->stats->ATK += ITEM_STATS[entity->item].ATK;
        entity->stats->SPD += ITEM_STATS[entity->item].SPD;
        entity->stats->PRO += ITEM_STATS[entity->item].PRO;
        entity->stats->CRT += ITEM_STATS[entity->item].CRT;
        entity->stats->HP += ITEM_STATS[entity->item].HP;
        entity->stats->PRE += ITEM_STATS[entity->item].PRE;
    }
}

static void set_field_player(combat_t *info, entity_t *player)
{
    for (int i = 0; i < NB_ENTITY_SQUAD; ++i) {
        if (player->squad[i] != NULL) {
            //set_item_stats_combat(player->squad[i]);
            info->field[i] = player->squad[i];
            player->squad[i]->rect.left = arc4random() % COMBAT_ANIMATION
                [info->field[i]->id][IDLE].nb_anim *
                COMBAT_ANIMATION[i][IDLE].y_max;
            sfSprite_setPosition(info->field[i]->display[COMBAT_STATE]->sprite,
                (sfVector2f){((i * 180) + 390) - 320 + (128 -
                COMBAT_ANIMATION[info->field[i]->id][IDLE].frame_x),
                350 + (128 - COMBAT_ANIMATION[info->field[i]->id]
                [IDLE].frame_x) * 3});
        } else
            info->field[i] = NULL;
    }
}

static void set_field_monster(combat_t *info, entity_t *monster)
{
    int ind = NB_ENTITY_SQUAD;

    for (int i = 7; i > NB_ENTITY_SQUAD - 1; --i) {
        if (monster->squad[i - NB_ENTITY_SQUAD] != NULL) {
            info->field[ind] = monster->squad[i - NB_ENTITY_SQUAD];
            sfSprite_setScale(monster->squad[i - NB_ENTITY_SQUAD]->display
                [COMBAT_STATE]->sprite, (sfVector2f){-3, 3});
            monster->squad[i - NB_ENTITY_SQUAD]->rect.left = arc4random() %
                COMBAT_ANIMATION[info->field[ind]->id]->nb_anim *
                COMBAT_ANIMATION[info->field[ind]->id]->y_max;
            sfSprite_setPosition(info->field[ind]->display[COMBAT_STATE]->
                sprite, (sfVector2f){((ind * 180) + 390) + 180 + (128 -
                COMBAT_ANIMATION[info->field[ind]->id][IDLE].frame_x),
                350 + (128 - COMBAT_ANIMATION[info->field[ind]->id][IDLE]
                .frame_x) * 3});
        } else
            info->field[ind] = NULL;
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
