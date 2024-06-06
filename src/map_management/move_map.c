/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** move_map.c
*/

#include "maps.h"

void move_map(dungeon_t *dungeon, double x, double y)
{
    sfVector2f pos = sfSprite_getPosition(dungeon->background.sprite);

    sfSprite_setPosition(dungeon->background.sprite,
        (sfVector2f){x * MAP_SQUARE + pos.x, y * MAP_SQUARE + pos.y});
}
