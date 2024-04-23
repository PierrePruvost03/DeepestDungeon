/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** player.h
*/

#include <unistd.h>
#include <stdlib.h>
#include <SFML/Audio.h>
#include <SFML/Graphics.h>

#ifndef PLAYER_H_
    #define PLAYER_H_

enum roles {
    KNIGHT = 0,
    WIZARD = 1,
    ASSASSIN = 2,
    ARCHER = 3,
};

enum item_type {
    RING,
    TRINKET
};

///////// STATS /////////

typedef struct stats_s {
    int ATK;
    int HP;
    int SPD;
    int CRT;
    int PRE;
    int PRO;
} stats_t;

///////// EQUIPEMENT /////////

typedef struct item_s {
    char *name;
    int id;
    int type;
    stats_t *mod;
} item_t;

typedef struct equipement_s {
    item_t *ring;
    item_t *trinket;
} equipement_t;

///////// PLAYER /////////

typedef struct player_s {
    int role;
    sprite_t player_sprite;
    int *pos;
    stats_t *stats;
    stats_t *mod;
    equipement_t *equipement;
} player_t;

#endif
