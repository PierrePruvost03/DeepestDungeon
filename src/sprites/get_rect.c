/*
** EPITECH PROJECT, 2023
** my_rpg
** File description:
** get_rect.c
*/

#include <SFML/Graphics.h>
#include "sprites.h"

sfIntRect get_rect(int index, int offset)
{
    sfIntRect rect;

    rect.left = RESIZE[index].x * offset;
    rect.top = 0;
    rect.width = RESIZE[index].x;
    rect.height = RESIZE[index].y;
    return rect;
}