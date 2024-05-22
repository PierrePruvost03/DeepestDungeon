/*
** EPITECH PROJECT, 2024
** my_hunter.c
** File description:
** my hunter game
*/

#include <SFML/Graphics.h>
#include <stdbool.h>
#include "my.h"
#include "sprites.h"

sfText *init_text(sfFont *font)
{
    sfText *text = sfText_create();

    sfText_setColor(text, sfBlack);
    sfText_setPosition(text, (sfVector2f){725, 523});
    sfText_setFont(text, font);
    sfText_setCharacterSize(text, 25);
    return text;
}

int is_in_hitbox(sfVector2i pos, int index)
{
    int resx = pos.x - POSITION[index].x;
    int resy = pos.y - POSITION[index].y;

    if (resx < RESIZE[index].x && resx > 0)
        if (resy < RESIZE[index].y && resy > 0)
            return true;
    return false;
}
