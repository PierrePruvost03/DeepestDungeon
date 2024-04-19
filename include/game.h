/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** game.h
*/

#include <unistd.h>
#include <stdlib.h>
#include <SFML/Audio.h>
#include <SFML/Graphics.h>

#include "sprites.h"
#include "statics.h"
#include "player.h"

#ifndef GAME_H_
    #define GAME_H_

//game
int game(sfRenderWindow *window, sprite_t *sprites, player_t *player);
int game_launcher(void);

//sprites
sprite_t *init_spritesarray(void);
void destroy_sprites(sprite_t *sprites);

//display
void display(sfRenderWindow *window, sprite_t *sprites);

//events
void event_listener(sfRenderWindow *window, sprite_t *sprites,
    player_t *player);

#endif
