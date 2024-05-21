/*
** EPITECH PROJECT, 2024
** add_pnj_to_group
** File description:
** functions to transform a pnj to an entity and add it to the crew
*/

#include "entity.h"
#include "game.h"
#include "combat.h"

entity_t *transform_pnj_to_entity(pnj_t *pnj)
{
    entity_t *new_pnj;

    new_pnj = setting_entity_from_file(pnj->type)
    new_pnj->name = pnj->name;
}

void add_pnj_to_squad(entity_t *player, pnj_t *pnj)
{
    size_t i = 0;

    for (; player->squad[i] != NULL; i++);
    player->squad[i] = transform_pnj_to_entity(pnj);
}