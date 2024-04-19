/*
** EPITECH PROJECT, 2024
** my.h
** File description:
** includes
*/

#include <unistd.h>
#include <stdlib.h>
#include <SFML/Audio.h>
#include <SFML/Graphics.h>

#include "sprites.h"
#include "statics.h"

#ifndef MY_H_
    #define MY_H_

/* PROJECT FUNCTIONS */
//game
int game(sfRenderWindow *window, sprite_t *sprites);
int game_launcher(void);

//sprites
sprite_t *init_spritesarray(void);
void destroy_sprites(sprite_t *sprites);

//display
void display(sfRenderWindow *window, sprite_t *sprites);

//events
void event_listener(sfRenderWindow *window, sprite_t *sprites);

/*  LIB FUNCTIONS   */
void free_arr(char **arr);
char **my_str_to_word_arr(char const *str, char c);

#endif
