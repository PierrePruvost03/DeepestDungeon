/*
** EPITECH PROJECT, 2024
** init_tuto
** File description:
** functions to initialise the tuto
*/

#include "game.h"
#include "maps.h"
#include "entity.h"
#include "tuto.h"

dungeon_t *init_tuto(entity_t *player)
{
    dungeon_t *dungeon = setup_dungeon(player);

    add_pnj(dungeon->pnjs, 1, 0);
    dungeon->pnjs[0]->pos[0] = 18;
    dungeon->pnjs[0]->pos[1] = 10;
    pars_pnj_file(dungeon->pnjs[0], ID_TUTO_PNJ_FILE);
    dungeon->co_map = (sfVector2i){0, 0};
    dungeon->maps[0][0].char_map = get_map_from_file(MAP_TUTO_ID);
    get_sprite_map(dungeon, player);
    return dungeon;
}
