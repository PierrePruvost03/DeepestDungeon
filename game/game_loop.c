/*
** EPITECH PROJECT, 2024
** my_paint.c
** File description:
** my hunter game
*/

#include "my.h"
#include "sprites.h"
#include "statics.h"

int game(sfRenderWindow *window, sprite_t *sprites)
{
    if (!window)
        return 84;
    while (sfRenderWindow_isOpen(window)) {
        event_listener(window, sprites);
        display(window, sprites);
        sfRenderWindow_display(window);
        sfRenderWindow_clear(window, sfBlack);
    }
    return 0;
}
