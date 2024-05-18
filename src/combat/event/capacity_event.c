/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** chose_focus_capa.c
*/

#include "combat.h"
#include "capacity.h"


static void close_event(sfRenderWindow *window, sfEvent event)
{
    while (sfRenderWindow_pollEvent(window, &event))
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
}

static void interaction_display_loop(sfRenderWindow *window, combat_t *info)
{
    sfClock *clock_combat = sfClock_create();
    sfTime time;
    float seconds = 0;
    sfEvent event;

    while (sfRenderWindow_isOpen(window) && seconds < 2.2) {
        time = sfClock_getElapsedTime(clock_combat);
        seconds = time.microseconds / 1000000.0;
        close_event(window, event);
        sfRenderWindow_clear(window, sfBlack);
        clock_restart(info);
        anim_idle_field(info);
        draw_combat(window, info);
        display_damage_hit(window, info, 5, sfFalse);
        sfRenderWindow_display(window);
    }
    sfClock_destroy(clock_combat);
}

static sfBool chose_focus(combat_t *info, int *focus)
{
    int chosed = 0;

    *focus = 4;
    return sfTrue;
}

void capacity_event(sfRenderWindow *window, combat_t *info, int key)
{
    int focus = 0;

    if (chose_focus(info, &focus) == sfTrue) {
        launch_capacity(info, focus,
            info->field[info->turn]->capacities[key - 3], key);
        interaction_display_loop(window, info);
        next_turn(info);
    }
}
