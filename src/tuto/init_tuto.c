/*
** EPITECH PROJECT, 2024
** init_tuto
** File description:
** functions to initialise the tuto
*/

#include "game.h"
#include "maps.h"
#include "entity.h"

dungeon_t *init_tuto(dungeon_t *dungeon, entity_t *player, pnj_t *pnj)
{
    dungeon_t *dungeon = setup_dungeon();

    add_pnj(dungeon->pnjs[0], 0);
    dungeon->pnjs[0]->pos[0] = 4;
    dungeon->pnjs[0]->pos[1] = 75;
    player = setting_entity_from_file(FIRE_KNIGHT);
    dungeon->id_actuall_map = 0;
    dungeon->maps[0]->map = get_map_from_file("files/tutos/map.txt");
    get_sprite_map(dungeon, player);
    return dungeon;
}
