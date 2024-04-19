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
void my_putchar(char c);
void free_arr(char **arr);
void my_putstr(char const *str);
int my_getnbr(char const *str);
int my_put_nbr(int nb);
int my_strlen(char const *str);
int nb_args_array(char **av);
char **my_str_to_word_arr(char const *str, char c);
void my_putstr_arr(char **array);
int my_strcmp(char *str1, char *str2);
char *my_strcat_auto(char *dest, char *str, int opt);
char *my_strcpy(char *dest, char *src);
char *my_str_addchar(char *str, char c, int opt);
char *my_str_delchar(char *str, int opt);

#endif
