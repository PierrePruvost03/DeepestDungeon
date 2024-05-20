/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** wizard_wanderer.c
*/
#include "combat.h"
#include "capacity.h"

void ww_attack_two(combat_t *info, int self, int focus)
{
    if (info->field[focus] != NULL) {
        info->field[focus]->mod->PRE -= 10;
    }
}

void ww_attack_three(combat_t *info, int self, int focus)
{
    if (info->field[focus] == NULL)
        return;
    info->field[focus]->mod->HP += 5;
    if (info->field[focus]->mod->HP > 0)
        info->field[focus]->mod->HP = 0;
}

void ww_attack_four(combat_t *info, int self, int focus)
{
    for (int i = NB_ENTITY_SQUAD; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL && info->field[i]->status != DEAD) {
            attack_entity(info->field[self], info->field[i]);
            hit_animation(info, i);
        }
    }
}
