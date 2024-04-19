/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** my.h
*/

#include <unistd.h>
#include <stdlib.h>
#include <SFML/Audio.h>
#include <SFML/Graphics.h>

#ifndef MY_H_
    #define MY_H_

void free_arr(char **arr);
char **my_str_to_word_arr(char const *str, char c);

#endif
