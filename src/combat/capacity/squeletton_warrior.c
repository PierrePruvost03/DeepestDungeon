/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** squeletton_warrior.c
*/

#include "combat.h"
#include "capacity.h"

void sqw_basic_attack(combat_t *info, int self, int focus)
{
    for (int i = 3; i > 0; --i) {
        if (info->field[i] != NULL && info->field[i]->status != DEAD) {
            info->field[i]->mod->HP -= 3;
            hit_animation(info, i);
            return;
        }
    }
}

void sqw_attack_two(combat_t *info, int self, int focus)
{
    if (info->field[focus] != NULL) {
        info->field[focus]->mod->PRE -= 10;
    }
}

void sqw_attack_three(combat_t *info, int self, int focus)
{
    if (info->field[focus] == NULL)
        return;
    info->field[focus]->mod->HP += 5;
    if (info->field[focus]->mod->HP > 0)
        info->field[focus]->mod->HP = 0;
}

void sqw_attack_four(combat_t *info, int self, int focus)
{
    for (int i = NB_ENTITY_SQUAD; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL && info->field[i]->status != DEAD) {
            info->field[i]->mod->HP -= 2;
            hit_animation(info, i);
        }
    }
}
