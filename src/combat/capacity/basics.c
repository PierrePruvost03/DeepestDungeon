/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** basics.c
*/

#include "combat.h"

sfBool is_hitting(entity_t *entity)
{
    int hit = 0;

    hit = arc4random() % 100;
    if (hit > entity->stats->PRE + entity->mod->PRE)
        return sfFalse;
    return sfTrue;
}

sfBool crit_chance(entity_t *entity)
{
    int crit = 0;

    crit = arc4random() % 100;
    if (crit < entity->stats->CRT + entity->mod->CRT)
        return sfTrue;
    return sfFalse;
}

void attack_entity(combat_t *info, int focus, cap_info_t *cap, int mod)
{
    int hit = info->field[info->turn]->stats->ATK + info->field
        [info->turn]->mod->ATK + (arc4random() % (1 - (-1) + 1) + (-1)) + mod;

    if (hit < 0)
        hit = 0;
    if (is_hitting(info->field[info->turn]) == sfFalse) {
        cap->entity_hit[focus] = 0;
        cap->type[focus] = MISS;
        return;
    }
    if (crit_chance(info->field[info->turn]) == sfTrue) {
        info->field[focus]->mod->HP -= hit * CRIT_DMG;
        cap->entity_hit[focus] = hit * CRIT_DMG;
        cap->type[focus] = CRIT;
    } else {
        info->field[focus]->mod->HP -= hit;
        cap->entity_hit[focus] = hit;
        cap->type[focus] = BASIC;
    }
    hit_animation(info, focus);
    return;
}
