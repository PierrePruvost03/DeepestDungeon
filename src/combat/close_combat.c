/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** close_combat.c
*/

#include "combat.h"
#include "my.h"

static void set_rect_back_to_explo(combat_t *info)
{
    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL)
            info->field[i]->rect = (sfIntRect){0, 0, 32, 32};
    }
}

static void set_stats_mod_back(combat_t *info)
{
    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL) {
            info->field[i]->mod->ATK = 0;
            info->field[i]->mod->CRT = 0;
            info->field[i]->mod->SPD = 0;
            info->field[i]->mod->PRE = 0;
            info->field[i]->mod->PRO = 0;
        }
    }
}

static void free_combat(combat_t *info)
{
    free(info->background);
    free(info->field);
    free(info->played);
    sfClock_destroy(info->clock);
    free(info);
}

static void clear_monster_squad(combat_t *info)
{
    for (int i = NB_ENTITY_SQUAD; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL) {
            destroy_entities(info->field[i]);
        }
    }
}

static void delete_item_stats_combat(combat_t *info)
{
    for (int i = 0; i < NB_ENTITY_SQUAD; ++i) {
        if (info->field[i] != NULL && info->field[i]->item != -1) {
            info->field[i]->stats->ATK -= ITEM_STATS[info->field[i]->item].ATK;
            info->field[i]->stats->SPD -= ITEM_STATS[info->field[i]->item].SPD;
            info->field[i]->stats->PRO -= ITEM_STATS[info->field[i]->item].PRO;
            info->field[i]->stats->CRT -= ITEM_STATS[info->field[i]->item].CRT;
            info->field[i]->stats->HP -= ITEM_STATS[info->field[i]->item].HP;
            info->field[i]->stats->PRE -= ITEM_STATS[info->field[i]->item].PRE;
        }
    }
}

static void dead_ally_removing(combat_t *info)
{
    for (int i = 0; i < NB_ENTITY_SQUAD; ++i) {
        if (info->field[i] != NULL && info->field[i]->status == DEAD) {
            destroy_entities(info->field[i]);
            info->field[i] = NULL;
        }
    }
}

void clear_combat(combat_t *info)
{
    logs(INFO, "Clearing combat...");
    dead_ally_removing(info);
    //delete_item_stats_combat(info);
    set_rect_back_to_explo(info);
    set_stats_mod_back(info);
    clear_monster_squad(info);
    free_combat(info);
    logs(SUCCESS, "Combat cleared OK");
}
