/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** main_event.c
*/
#include "combat.h"
#include "capacity.h"

static void combat_mouse_click(sfRenderWindow *window, combat_t *info)
{
    sfVector2i pos = sfMouse_getPositionRenderWindow(window);
}

static void combat_keyboard_click(sfRenderWindow *window, combat_t *info)
{
    if (sfKeyboard_isKeyPressed(sfKeyA)) {
        //CAPACITY[1](info, info->turn, 4);
    }
}

void combat_event_manager(sfRenderWindow *window, combat_t *info)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        if (event.type == sfEvtMouseButtonPressed)
            combat_mouse_click(window, info);
        if (event.type == sfEvtKeyPressed)
            combat_keyboard_click(window, info);
    }
}
