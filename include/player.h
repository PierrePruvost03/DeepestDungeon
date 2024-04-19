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

typedef struct player_s {
    int role;
    sprite_t player_sprite;
    int *pos;
    int speed;
    int health;
    int attack_1;
    int attack_2;
    int attack_3;
    int attack_4;
    int energy;
} player_t;

#endif
