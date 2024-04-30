/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** main_event.c
*/
#include "combat.h"

static void combat_mouse_click(sfRenderWindow *window)
{
}

static void combat_keyboard_click(sfRenderWindow *window, entity_t *player)
{
    if (sfKeyboard_isKeyPressed(sfKeyNum1)) {
        player->mod->HP -= 10;
    }
}

void combat_event_manager(sfRenderWindow *window, entity_t *player)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        if (event.type == sfEvtMouseButtonPressed)
            combat_mouse_click(window);
        if (event.type == sfEvtKeyPressed)
            combat_keyboard_click(window, player);
    }
}
