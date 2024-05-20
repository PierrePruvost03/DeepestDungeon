/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** wizard_wanderer.c
*/
#include "combat.h"
#include "capacity.h"

void ww_smoke_screen(combat_t *info, int self, int focus, cap_info_t *cap)
{
    if (info->field[focus] == NULL)
        return;
    info->field[focus]->mod->PRE -= 10;
    cap->entity_hit[focus] = -10;
    cap->type[focus] = STAT_DOWN;
}

void ww_heal(combat_t *info, int self, int focus, cap_info_t *cap)
{
    int overflow = 0;
    int heal = arc4random() % (1 - (-1) + 1) + (-1);

    if (info->field[focus] == NULL)
        return;
    if (crit_chance(info->field[self]) == sfTrue) {
        heal += 5 * CRIT_DMG;
        cap->type[focus] = HEAL_CRIT;
    } else {
        heal += 5;
        cap->type[focus] = HEAL;
    }
    info->field[focus]->mod->HP += heal;
    if (info->field[focus]->mod->HP > 0) {
        heal = heal - info->field[focus]->mod->HP;
        info->field[focus]->mod->HP = 0;
    }
    cap->entity_hit[focus] = heal;
}

void ww_wind_slash(combat_t *info, int self, int focus, cap_info_t *cap)
{
    for (int i = NB_ENTITY_SQUAD; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL && info->field[i]->status != DEAD) {
            attack_entity(info, self, i, cap);
            hit_animation(info, i);
        }
    }
}
