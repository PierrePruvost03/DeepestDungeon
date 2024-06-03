/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** do_effect.c
*/

#include "combat.h"

void do_effect_by_type(combat_t *info, int effect)
{
    if (effect == BLEED_EFFECT) {
        info->field[info->turn]->effects.bleed[NB_TURN_EFFECT] -= 1;
        info->field[info->turn]->mod->hp -= info->field[info->turn]->effects.bleed[DAMAGES_EFFECT];
        if (info->field[info->turn]->effects.bleed[NB_TURN_EFFECT] <= 0)
            info->field[info->turn]->effects.bleed[DAMAGES_EFFECT] = 0;
    }
    if (effect == BURN_EFFECT) {
        info->field[info->turn]->effects.burn[NB_TURN_EFFECT] -= 1;
        info->field[info->turn]->mod->hp -= info->field[info->turn]->effects.burn[DAMAGES_EFFECT];
        if (info->field[info->turn]->effects.burn[NB_TURN_EFFECT] <= 0)
            info->field[info->turn]->effects.burn[DAMAGES_EFFECT] = 0;
    }
    if (effect == STUN_EFFECT) {
        info->field[info->turn]->effects.stun[NB_TURN_EFFECT] = -1;
        next_turn(info);
    }
}
