/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** player.h
*/
#include "sprites.h"

#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>
#include <SFML/Graphics.h>

#ifndef PLAYER_H_
    #define PLAYER_H_

//Sprite for entitys
    #define EXPLO_STATE 0
    #define COMBAT_STATE 1
    #define LEFT 0
    #define RIGHT 1
    #define UP 2
    #define DOWN 3
    #define IDLE_EXPLO 2
    #define NB_PNJ 10
    #define DONE 0
    #define NOT_DONE 1
    #define PNJ_INDEX 7
    #define DIALOGUE_SQUAD_FULL "Oh ! Your team is full... Come back later !"

enum entity {
    FIRE_KNIGHT = 0,
    WIZARD_WANDERER = 1,
    NINJA_PEASANT = 2,
    SAMURAI = 3,
    SQ_WARRIOR = 4,
    SQ_SPEAR = 5,
    SQ_ARC = 6,
    KNIGHT_PRINCE = 7,
    FIRE_WIZARD = 8,
    LIGHTNING_MAGE = 9,
    SAMURAI_ARCHER = 10,
    SAMURAI_COMMANDER = 11,
    NINJA_MONK = 12,
    KUNOICHI = 13,
};

static char *ENTITY_INFO_FILEPATH[] = {
    "assets/characters/fire_knight.txt",
    "assets/characters/wizard_wanderer.txt",
    "assets/characters/ninja_peasant.txt",
    "assets/characters/samurai.txt",
    "assets/characters/sq_warrior.txt",
    "assets/characters/sq_spear.txt",
    "assets/characters/sq_arc.txt",
    "assets/characters/wizard_wanderer.txt",
    "assets/characters/fire_wizard.txt",
    "assets/characters/lightning_mage.txt",
    "assets/characters/samurai_archer.txt",
    "assets/characters/samurai_commander.txt",
    "assets/characters/ninja_monk.txt",
    "assets/characters/kunoichi.txt",
};

static char *ENTITY_EXPLO_SPRITE_FILEPATH[] = {
    "assets/Heroes/Knight/knight-run-left.png",
    "assets/Heroes/Knight/knight-run-right.png",
    "assets/Heroes/Knight/knight-idle-left.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
    "assets/Heroes/Knight/knight-idle-right.png",
};

static char *PNJS_FILE[] = {
    "files/pnjs/pnj1.txt",
    "files/pnjs/pnj2.txt",
    "files/pnjs/pnj3.txt",
    "files/pnjs/pnj4.txt",
    "files/pnjs/pnj4.txt",
    "files/pnjs/pnj5.txt",
    "files/pnjs/pnj6.txt",
    "files/pnjs/pnj7.txt",
    "files/pnjs/pnj8.txt",
    "files/pnjs/pnj9.txt",
    "files/pnjs/pnj10.txt",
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

    #define INVENTORY_SIZE 10
    #define NB_ENTITY_SQUAD 4

///////// ENTITY /////////

typedef struct text_s {
    sfText *text;
    char *dialogue;
    sprite_t *sprite;
} text_t;

typedef struct pnj_s {
    char *name;
    int id;
    sfVector2i co_room;
    int type;
    bool is_talking;
    int status_quest;
    char **dialogue;
    int dialogue_line;
    text_t *text;
    sprite_t *display[2];
    sfIntRect rect;
    int pos[2];
} pnj_t;

/* Structure for the entity */
typedef struct entity_s {
    int id;
    sprite_t *display[2];
    sfIntRect rect;
    int status;
    int *pos;
    char *name;
    stats_t *stats;
    stats_t *mod;
    sfRectangleShape **spells;
    int *capacities;
    item_t inventory[INVENTORY_SIZE];
    struct entity_s **squad;
    int orientation;
    int movement;
    sfClock *clock;
} entity_t;

///////// FUNCTIONS /////////

/* Setting up */
entity_t *setting_entity_from_file(int entity_enum);
void set_entity_sprite_combat(entity_t *entity, int entity_enum);
void set_entity_sprite_explo(entity_t *entity, int entity_enum);

/* PNJS */
void add_pnj(pnj_t *pnj, int i);
pnj_t **setup_pnjs(void);
int squad_size(entity_t *player);
entity_t *transform_pnj_to_entity(pnj_t *pnj);
void add_pnj_to_squad(entity_t *player, pnj_t *pnj);
void add_entity_to_squad(entity_t *entity_squad, entity_t *new_entity,
    int pose);

/* Display */
void display_player(sfRenderWindow *window, entity_t *player);


#endif
