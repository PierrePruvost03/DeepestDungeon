/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** capa_interaction.c
*/

#include "combat.h"
#include "capacity.h"

void hit_animation(combat_t *info, int focus)
{
    if (info->field[focus]->status != DEAD) {
        if (is_alive(info->field[focus]) == sfFalse)
            change_sprite_action(info->field[focus], DEAD);
        else
            change_sprite_action(info->field[focus], HURT);
    }
}

void launch_capacity(combat_t *info, int focus, int capacity_index,
    int capa_id)
{
    change_sprite_action(info->field[info->turn], capa_id);
    CAPACITY[capacity_index].func(info, info->turn, focus);
}
