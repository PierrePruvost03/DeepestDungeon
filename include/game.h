/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** game.h
*/
#include "sprites.h"
#include "statics.h"
#include "entity.h"
#include "maps.h"

#ifndef GAME_H_
    #define GAME_H_

//game
int game(sfRenderWindow *window, sprite_t *sprites, entity_t *entity);
void find_p_in_map(maps_t *map, pnj_t *pnj);
void manage_pnj(dungeon_t *d, entity_t *p, sfRenderWindow *w, sprite_t *s);
int game_launcher(void);

//sprites
sprite_t *init_spritesarray(void);
void destroy_sprites(sprite_t *sprites);

//display
void display(dungeon_t *d, entity_t *p, sfRenderWindow *w, sprite_t *sprites);

//events
void event_listener(sfRenderWindow *window, sprite_t *sprites,
    entity_t *entity, dungeon_t *dungeon);

//menus
void parameters(sfRenderWindow *window, sprite_t *sprites);

//utils
maps_t *get_actual_map(dungeon_t *dungeon);

#endif
