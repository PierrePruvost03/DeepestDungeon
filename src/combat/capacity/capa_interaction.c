/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** capa_interaction.c
*/

#include "combat.h"
#include "capacity.h"

void basic_attack(combat_t *info, int self, int focus)
{
    int result = 0;

    for (int i = 4; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL && info->field[i]->status != DEAD) {
            result = attack_entity(info->field[self], info->field[i]);
            if (result == MISS)
                return;
            hit_animation(info, i);
            return;
        }
    }
}

void launch_capacity(combat_t *info, int focus, int capacity_index,
    int capa_id)
{
    change_sprite_action(info->field[info->turn], capa_id);
    CAPACITY[capacity_index].func(info, info->turn, focus);
}
