/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** combat.h
*/
#include "game.h"

#ifndef COMBAT_H_
    #define COMBAT_H_

//////////////// STATICS ////////////////

    #define COMBAT_BG "assets/combat_bg.jpg"
    #define NB_ENTITY_SQUAD 4

//////////////// STRUCTURE ////////////////

typedef struct combat_s {
    entity_t **field;
} combat_t;

//////////////// FUNCTION ////////////////

/* Main loop */
void combat_loop(sfRenderWindow *window, entity_t *player);
sfBool is_combat_start(dungeon_t *dungeon, entity_t *player);

/* Events */
void combat_event_manager(sfRenderWindow *window, entity_t *player);

/* Set up */
combat_t *set_combat(entity_t *player);
sprite_t *set_background(combat_t *info);

/* Display */
void draw_combat(sfRenderWindow *window, combat_t *info, sprite_t *background);

#endif
