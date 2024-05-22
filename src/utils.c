/*
** EPITECH PROJECT, 2024
** my_hunter.c
** File description:
** my hunter game
*/

#include <SFML/Graphics.h>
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
