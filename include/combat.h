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
    #define NB_ENTITY_COMBAT 8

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

#endif