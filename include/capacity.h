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
void attack_entity(combat_t *info, int focus, cap_info_t *cap, int mod);
sfBool crit_chance(entity_t *entity);
sfBool is_hitting(entity_t *entity);

//////////////// CAPACITIES ////////////////

/* Basic attack */
void ally_basic_attack(combat_t *info, int self, int focus, cap_info_t *cap);
void monster_basic_attack(combat_t *info, int self, int focus,
    cap_info_t *cap);

/* Fire Knight */
void kf_fire_ball(combat_t *info, int self, int focus, cap_info_t *cap);
void kf_flame_blade(combat_t *info, int self, int focus, cap_info_t *cap);
void kf_block(combat_t *info, int self, int focus, cap_info_t *cap);

/* Fire Wizard */
void fw_back_slash(combat_t *info, int self, int focus, cap_info_t *cap);
void fw_fire_ball(combat_t *info, int self, int focus, cap_info_t *cap);
void fw_flame_throw(combat_t *info, int self, int focus, cap_info_t *cap);

/* Kunoichi */
void k_slow(combat_t *info, int self, int focus, cap_info_t *cap);
void k_heal(combat_t *info, int self, int focus, cap_info_t *cap);
void k_throw_enscent(combat_t *info, int self, int focus, cap_info_t *cap);

/* Lightning Mage */
void lm_blind_spark(combat_t *info, int self, int focus, cap_info_t *cap);
void lm_light_ball(combat_t *info, int self, int focus, cap_info_t *cap);
void lm_paralyze(combat_t *info, int self, int focus, cap_info_t *cap);

/* Ninja Monk */
void nm_kill_front(combat_t *info, int self, int focus, cap_info_t *cap);
void nm_backblade(combat_t *info, int self, int focus, cap_info_t *cap);
void nm_canalisation(combat_t *info, int self, int focus, cap_info_t *cap);

/* Wizard Wanderer */
void ww_smoke_screen(combat_t *info, int self, int focus, cap_info_t *cap);
void ww_heal(combat_t *info, int self, int focus, cap_info_t *cap);
void ww_wind_slash(combat_t *info, int self, int focus, cap_info_t *cap);

/* Squeletton Warrior */
void sqw_breaker(combat_t *info, int self, int focus, cap_info_t *cap);
void sqw_bleeder(combat_t *info, int self, int focus, cap_info_t *cap);
void sqw_protect(combat_t *info, int self, int focus, cap_info_t *cap);

//////////////// STRUCTURE ////////////////

enum type_target {
    SELECT,
    DEFINED,
    SELF
};

typedef struct capa_s {
    int type;
    int range[NB_ENTITY_SQUAD * 2];
    int focus[NB_ENTITY_SQUAD * 2];
    void (*func)(combat_t *info, int self, int focus, cap_info_t *cap);
} capa_t;

//////////////// ARRAY ////////////////

static capa_t CAPACITY[] = {
    {
        0,
        {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0},
        NULL
    },
    {
        DEFINED,
        {1, 1, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 1},
        &ally_basic_attack
    },
    {
        DEFINED,
        {0, 0, 0, 0, 1, 1, 1, 1}, {1, 1, 1, 1, 0, 0, 0, 0},
        &monster_basic_attack
    },
    {
        DEFINED,
        {1, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 1, 1, 0},
        &ww_smoke_screen
    },
    {
        SELECT,
        {1, 1, 0, 0, 0, 0, 0, 0}, {1, 1, 1, 1, 0, 0, 0, 0},
        &ww_heal
    },
    {
        DEFINED,
        {1, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 1},
        &ww_wind_slash
    },
    {
        SELECT,
        {0, 0, 0, 0, 1, 1, 0, 0}, {0, 1, 1, 1, 0, 0, 0, 0},
        &sqw_bleeder
    },
    {
        SELECT,
        {0, 0, 0, 0, 1, 1, 0, 0}, {0, 1, 1, 1, 0, 0, 0, 0},
        &sqw_breaker
    },
    {
        SELF,
        {0, 0, 0, 0, 1, 1, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0},
        &sqw_protect
    },
    {
        SELECT,
        {0, 0, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 0, 0},
        &kf_fire_ball
    },
    {
        SELECT,
        {0, 0, 1, 1, 0, 0, 0, 0}, {0, 0, 1, 1, 0, 0, 0, 0},
        &kf_block
    },
    {
        DEFINED,
        {0, 0, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 0},
        &kf_flame_blade
    },
    {
        DEFINED,
        {1, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 1},
        &fw_back_slash
    },
    {
        DEFINED,
        {1, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 1},
        &fw_fire_ball
    },
    {
        DEFINED,
        {1, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 0, 0},
        &fw_flame_throw
    },
    {
        SELECT,
        {1, 1, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 0},
        &k_slow
    },
    {
        DEFINED,
        {1, 1, 0, 0, 0, 0, 0, 0}, {1, 1, 1, 1, 0, 0, 0, 0},
        &k_throw_enscent
    },
    {
        SELECT,
        {1, 1, 0, 0, 0, 0, 0, 0}, {1, 1, 1, 1, 0, 0, 0, 0},
        &k_heal
    },
    {
        DEFINED,
        {0, 1, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 0, 0},
        &lm_blind_spark
    },
    {
        DEFINED,
        {0, 1, 1, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 1, 1},
        &lm_light_ball
    },
    {
        DEFINED,
        {0, 1, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 1, 0, 0},
        &lm_paralyze
    },
    {
        DEFINED,
        {0, 1, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 0, 0, 0},
        &nm_kill_front
    },
    {
        SELECT,
        {0, 0, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 1, 1},
        &nm_backblade
    },
    {
        SELF,
        {1, 1, 1, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0},
        &nm_canalisation
    },
};

#endif
