/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** wizard_wanderer.c
*/
#include "combat.h"

void ww_attack_one(combat_t *info, int self, int focus)
{
    if (info->field[focus] != NULL) {
        info->field[focus]->mod->HP -= 10;
    }
}

void ww_attack_two(combat_t *info, int self, int focus)
{
    for (int i = NB_ENTITY_SQUAD / 2; i < NB_ENTITY_SQUAD; ++i) {
        if (info->field[i + NB_ENTITY_SQUAD] != NULL) {
            info->field[i + NB_ENTITY_SQUAD]->mod->HP -= 6;
        }
    }
}

void ww_attack_three(combat_t *info, int self, int focus)
{
    if (info->field[self] != NULL) {
        info->field[self]->mod->HP += 5;
    }
}

void ww_attack_four(combat_t *info, int self, int focus)
{
    for (int i = NB_ENTITY_SQUAD / 2; i < NB_ENTITY_SQUAD; ++i) {
        if (info->field[i + NB_ENTITY_SQUAD] != NULL) {
            info->field[i + NB_ENTITY_SQUAD]->mod->PRE -= 6;
        }
    }
}
