/*
** EPITECH PROJECT, 2023
** my_rpg
** File description:
** displays.c
*/

#include "my.h"

void display(sfRenderWindow *window, sprite_t *sprites)
{
    sfRenderWindow_drawSprite(window, sprites[TEST_BACKGROUND].sprite, NULL);
}
