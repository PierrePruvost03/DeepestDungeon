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

static void keyboard_focus_event(sfRenderWindow *window, combat_t *info)
{
    if (info->capa_pressed == 0)
        return;
    if (sfKeyboard_isKeyPressed(sfKeyNum1))
        capacity_event(window, info, info->capa_pressed, 0);
    if (sfKeyboard_isKeyPressed(sfKeyNum2))
        capacity_event(window, info, info->capa_pressed, 1);
    if (sfKeyboard_isKeyPressed(sfKeyNum3))
        capacity_event(window, info, info->capa_pressed, 2);
    if (sfKeyboard_isKeyPressed(sfKeyNum4))
        capacity_event(window, info, info->capa_pressed, 3);
    if (sfKeyboard_isKeyPressed(sfKeyNum5))
        capacity_event(window, info, info->capa_pressed, 4);
    if (sfKeyboard_isKeyPressed(sfKeyNum6))
        capacity_event(window, info, info->capa_pressed, 5);
    if (sfKeyboard_isKeyPressed(sfKeyNum7))
        capacity_event(window, info, info->capa_pressed, 6);
    if (sfKeyboard_isKeyPressed(sfKeyNum8))
        capacity_event(window, info, info->capa_pressed, 7);
}

static void combat_keyboard_click(sfRenderWindow *window, combat_t *info)
{
    if (info->turn >= NB_ENTITY_SQUAD)
        return;
    if (sfKeyboard_isKeyPressed(sfKeyA))
        info->capa_pressed = CAPA_1;
    if (sfKeyboard_isKeyPressed(sfKeyZ))
        info->capa_pressed = CAPA_2;
    if (sfKeyboard_isKeyPressed(sfKeyE))
        info->capa_pressed = CAPA_3;
    if (sfKeyboard_isKeyPressed(sfKeyR))
        info->capa_pressed = CAPA_4;
    keyboard_focus_event(window, info);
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
