/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** create_monster_squad.c
*/

#include "combat.h"

entity_t *set_monster_squad(entity_t *player)
{
    entity_t *monster = setting_entity_from_file(SQ_WARRIOR);

    add_entity_to_squad(monster, setting_entity_from_file(SQ_ARC), 0);
    add_entity_to_squad(monster, setting_entity_from_file(SQ_ARC), 1);
    add_entity_to_squad(monster, setting_entity_from_file(SQ_SPEAR), 2);
    return monster;
}
