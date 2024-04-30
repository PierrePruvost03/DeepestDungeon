/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** player.h
*/
#include "sprites.h"
#include <unistd.h>
#include <stdlib.h>
#include <SFML/Graphics.h>

#ifndef PLAYER_H_
    #define PLAYER_H_

enum entity {
    KNIGHT = 0,
    WIZARD = 1,
    ASSASSIN = 2,
    ARCHER = 3,
};

static char *ENTITY_INFO_FILEPATH[] = {
    "assets/characters/knight.txt",
    "assets/characters/wizard.txt",
    "assets/characters/assassin.txt",
    "assets/characters/archer.txt"
};

static char *ENTITY_EXPLO_SPRITE_FILEPATH[] = {
    "NULL",
    "assets/characters/explo_sprites/wizard.png",
    "NULL",
    "NULL"
};

static char *ENTITY_COMBAT_SPRITE_FILEPATH[] = {
    "NULL",
    "assets/characters/combat_sprites/wizard.jpg",
    "NULL",
    "NULL"
};

// Reading file for setting up
    #define NAME_ENT "##name"
    #define STATS_ENT "##stats"
    #define CAPA_ENT "##capacity"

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

typedef struct equipment_s {
    item_t *ring;
    item_t *trinket;
} equipment_t;

///////// ENTITY /////////

typedef struct entity_s {
    sprite_t *display;
    sfIntRect rect;
    int *pos;
    char *name;
    stats_t *stats;
    stats_t *mod;
    equipment_t *equipment;
    struct entity_s **squad;
} entity_t;

///////// FUNCTIONS /////////

entity_t *setting_entity_from_file(int entity_enum);

#endif
