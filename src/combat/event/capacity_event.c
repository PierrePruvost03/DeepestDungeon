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

static void interaction_display_loop(sfRenderWindow *window,
    combat_t *info, cap_info_t *cap)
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
        display_damage_hit(window, info, cap);
        sfRenderWindow_display(window);
    }
    sfClock_destroy(clock_combat);
}

void monster_capacity_event(sfRenderWindow *window, combat_t *info)
{
    int random_focus = 0;

    while (info->field[random_focus] == NULL)
        random_focus = arc4random() % (3 - (0) + 1) + (0);
    capacity_event(window, info, arc4random() % 4 + 3, random_focus);
}

void capacity_event(sfRenderWindow *window, combat_t *info, int key,
    int focus)
{
    cap_info_t *cap = NULL;

    info->capa_pressed = 0;
    cap = launch_capacity(info, focus,
        info->field[info->turn]->capacities[key - 3], key);
    interaction_display_loop(window, info, cap);
    next_turn(info);
    free(cap);
}
