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
void launch_capacity(combat_t *info, int focus, int capacity_index,
    int capa_id);

//////////////// CAPACITIES ////////////////

/* Wizard Wanderer */
void ww_attack_one(combat_t *info, int self, int focus);
void ww_attack_two(combat_t *info, int self, int focus);
void ww_attack_three(combat_t *info, int self, int focus);
void ww_attack_four(combat_t *info, int self, int focus);

/* Squeletton Warrior */
void sqw_basic_attack(combat_t *info, int self, int focus);
void sqw_attack_two(combat_t *info, int self, int focus);
void sqw_attack_three(combat_t *info, int self, int focus);
void sqw_attack_four(combat_t *info, int self, int focus);

//////////////// STRUCTURE ////////////////

typedef struct capa_s {
    void (*func)(combat_t *info, int self, int focus);
} capa_t;

//////////////// ARRAY ////////////////

static capa_t CAPACITY[] = {
    NULL,
    {&ww_attack_one},
    {&ww_attack_two},
    {&ww_attack_three},
    {&ww_attack_four},
    {&sqw_basic_attack},
    {&sqw_attack_two},
    {&sqw_attack_three},
    {&sqw_attack_four},
};

#endif
