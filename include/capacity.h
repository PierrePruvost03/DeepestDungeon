/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** capacity.h
*/

#include "combat.h"

#ifndef CAPACITY_H_
    #define CAPACITY_H_

//////////////// FUNCTIONS ////////////////

/* Capacity interaction */
cap_info_t *launch_capacity(combat_t *info, int focus, int capacity_index,
    int capa_id);

/* Capacity Usage */
void attack_entity(combat_t *info, int self, int focus, cap_info_t *cap);
sfBool crit_chance(entity_t *entity);
sfBool is_hitting(entity_t *entity);

//////////////// CAPACITIES ////////////////

/* Basic attack */
void ally_basic_attack(combat_t *info, int self, int focus, cap_info_t *cap);
void monster_basic_attack(combat_t *info, int self, int focus,
    cap_info_t *cap);

/* Wizard Wanderer */
void ww_smoke_screen(combat_t *info, int self, int focus, cap_info_t *cap);
void ww_heal(combat_t *info, int self, int focus, cap_info_t *cap);
void ww_wind_slash(combat_t *info, int self, int focus, cap_info_t *cap);

/* Squeletton Warrior */
void sqw_breaker(combat_t *info, int self, int focus, cap_info_t *cap);
void sqw_bleeder(combat_t *info, int self, int focus, cap_info_t *cap);
void sqw_protect(combat_t *info, int self, int focus, cap_info_t *cap);

//////////////// STRUCTURE ////////////////

typedef struct capa_s {
    int range[NB_ENTITY_SQUAD * 2];
    int focus[NB_ENTITY_SQUAD * 2];
    void (*func)(combat_t *info, int self, int focus, cap_info_t *cap);
} capa_t;

//////////////// ARRAY ////////////////

static capa_t CAPACITY[] = {
    {
        {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0},
        NULL
    },
    {
        {1, 1, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 1},
        &ally_basic_attack
    },
    {
        {0, 0, 0, 0, 1, 1, 1, 1}, {1, 1, 1, 1, 0, 0, 0, 0},
        &monster_basic_attack
    },
    {
        {1, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 1, 1, 0},
        &ww_smoke_screen
    },
    {
        {1, 1, 0, 0, 0, 0, 0, 0}, {1, 1, 1, 1, 0, 0, 0, 0},
        &ww_heal
    },
    {
        {1, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 1},
        &ww_wind_slash
    },
    {
        {0, 0, 0, 0, 1, 1, 0, 0}, {0, 1, 1, 1, 0, 0, 0, 0},
        &sqw_bleeder
    },
    {
        {0, 0, 0, 0, 1, 1, 0, 0}, {0, 1, 1, 1, 0, 0, 0, 0},
        &sqw_breaker
    },
    {
        {0, 0, 0, 0, 1, 1, 0, 0}, {0, 0, 0, 0, 1, 1, 0, 0},
        &sqw_protect
    },
};

#endif
