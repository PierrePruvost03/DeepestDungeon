/*
** EPITECH PROJECT, 2023
** event_manage.c
** File description:
** managing event
*/

#include "my.h"
#include "sprites.h"

static void manage_keyboard_click(sfRenderWindow *window, sprite_t *sprites)
{
    int a = 0;

    if (sfKeyboard_isKeyPressed(sfKeyF))
        a = 1;
}

static void manage_mouse_click(sfRenderWindow *window, sprite_t *sprites)
{
    sfVector2i pos = sfMouse_getPositionRenderWindow(window);
}

void event_listener(sfRenderWindow *window, sprite_t *sprites)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        if (event.type == sfEvtMouseButtonPressed)
            manage_mouse_click(window, sprites);
        if (event.type == sfEvtKeyPressed)
            manage_keyboard_click(window, sprites);
    }
}
