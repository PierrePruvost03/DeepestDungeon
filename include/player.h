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

typedef struct stats_s {
    int ATK;
    int HP;
    int SPD;
    int CRT;
    int PRE;
    int PRO;
} stats_t;

typedef struct equipement_s {
    int talisment;
} equipement_t;

typedef struct player_s {
    int role;
    stats_t *stats;
    stats_t *mod;
    equipement_t *equipement;
    sprite_t player_sprite;
    int *pos;
} player_t;

#endif
