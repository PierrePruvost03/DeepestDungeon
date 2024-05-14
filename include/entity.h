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

//Sprite for entitys
    #define EXPLO_STATE 0
    #define COMBAT_STATE 1

enum entity {
    KNIGHT = 0,
    WIZARD_WANDERER = 1,
    ASSASSIN = 2,
    ARCHER = 3,
    SQ_WARRIOR = 4,
    SQ_SPEAR = 5,
    SQ_ARC = 6,
};

static char *ENTITY_INFO_FILEPATH[] = {
    "assets/characters/knight.txt",
    "assets/characters/wizard_wanderer.txt",
    "assets/characters/assassin.txt",
    "assets/characters/archer.txt",
    "assets/characters/sq_warrior.txt",
    "assets/characters/sq_spear.txt",
    "assets/characters/sq_arc.txt"
};

static char *ENTITY_EXPLO_SPRITE_FILEPATH[] = {
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png"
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
    int ATK;    /*Attack*/
    int HP;     /*Health*/
    int SPD;    /*Speed*/
    int CRT;    /*Critical chance*/
    int PRE;    /*Precision*/
    int PRO;    /*Protection*/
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

/* Structure for the entity */
typedef struct entity_s {
    int id;                     /*ID of the entity*/
    sprite_t *display[2];       /*Display exploration[0] - Display combat[1]*/
    sfIntRect rect;             /*Rectangle for display*/
    int status;                 /*Combat state*/
    int *pos;                   /*Position in map*/
    char *name;                 /*Name of the entity*/
    stats_t *stats;             /*Combat stats*/
    stats_t *mod;               /*Combat stat modifiers*/
    int *capacities;            /*ID of the capacities the entity has*/
    equipment_t *equipment;     /*Equipement of the entity*/
    struct entity_s **squad;    /*List of entity linked*/
} entity_t;

///////// FUNCTIONS /////////

/* Setting up */
entity_t *setting_entity_from_file(int entity_enum);
void set_entity_sprite_combat(entity_t *entity, int entity_enum);
void set_entity_sprite_explo(entity_t *entity, int entity_enum);

/* Other */
void add_entity_to_squad(entity_t *entity_squad, entity_t *new_entity,
    int pose);

#endif
