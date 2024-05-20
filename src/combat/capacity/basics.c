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

int attack_entity(entity_t *attacker, entity_t *defender)
{
    if (is_hitting(attacker) == sfFalse)
        return MISS;
    if (crit_chance(attacker) == sfTrue) {
        defender->mod->HP -= (attacker->mod->ATK +
            arc4random() % 2 - 2) * CRIT_DMG;
        return CRIT;
    }
    defender->mod->HP -= attacker->mod->ATK + arc4random() % 2 - 2;
    return BASIC;
}
