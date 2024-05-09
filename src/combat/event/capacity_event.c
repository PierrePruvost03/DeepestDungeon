/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** chose_focus_capa.c
*/

#include "combat.h"
#include "capacity.h"

static sfBool chose_focus(combat_t *info, int *focus)
{
    int chosed = 0;

    *focus = 4;
    return sfTrue;
}


void capacity_event(combat_t *info, int key)
{
    int focus = 0;

    if (chose_focus(info, &focus) == sfTrue) {
        launch_capacity(info, focus,
            info->field[info->turn]->capacities[key - 3], key);
        next_turn(info);
    }
}
